using System;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Threading;
using Unity.Profiling;
using UnityEngine;
using Debug = UnityEngine.Debug;

namespace Maru.GameAudio
{
    // The component adapts Unity's audio buffer; all synthesis remains native.
    // Each exported module generates a sealed subclass naming its own binding.
    [RequireComponent(typeof(AudioSource))]
    public abstract class MaruGameSource : MonoBehaviour
    {
        [Serializable] public struct Parameter { public string path; public float value; }
        [SerializeField] Parameter[] initialParameters = new Parameter[0];
        [Tooltip("Record native process and callback durations (allocation-free ring).")]
        [SerializeField] bool recordTimings;
        public const int TimingCapacity = 16384;
        static readonly ProfilerMarker ProcessMarker = new ProfilerMarker("Maru.GameAudio.Process");
        IntPtr instance;
        int active, readers;
        int processFailures;
        long[] nativeTicks, callbackTicks;
        int[] callbackFrames;
        int timingCount;
        AudioSource source;
        AudioClip clockClip;
        public abstract MaruGameModule Module { get; }
        public bool Ready => Volatile.Read(ref active) != 0;
        public int ProcessFailures => Volatile.Read(ref processFailures);
        public ulong Frame => Ready ? Module.Frame(instance) : 0;
        public ulong LateEvents => Ready ? Module.LateEvents(instance) : 0;
        public int SampleRate { get; private set; }
        // Callbacks recorded since enable; the ring keeps the latest TimingCapacity.
        public int TimingCount => Volatile.Read(ref timingCount);
        public bool RecordTimings
        {
            get => recordTimings;
            set { if (!Ready) recordTimings = value; }
        }

        protected virtual void OnEnable()
        {
            source = GetComponent<AudioSource>();
            AudioSettings.OnAudioConfigurationChanged += ConfigurationChanged;
            StartNative();
        }
        void StartNative()
        {
            SampleRate = AudioSettings.outputSampleRate;
            var module = Module;
            try
            {
                if (module.AbiVersion() != 1 || Marshal.PtrToStringAnsi(module.ModuleId()) != module.Id)
                    throw new InvalidOperationException("Native ABI or module identity does not match this integration.");
                if (module.ParameterCount() != module.Parameters.Length)
                    throw new InvalidOperationException("Native parameter count does not match the generated Inspector.");
                foreach (var parameter in module.Parameters)
                    if (module.ParameterIndex(parameter.path) != parameter.index)
                        throw new InvalidOperationException("Native parameter identity does not match: " + parameter.path);
                instance = module.Create(SampleRate);
            }
            catch (Exception e) { Debug.LogError("Maru native audio could not load " + module.Library + ": " + e.Message, this); return; }
            if (instance == IntPtr.Zero) { Debug.LogError("Maru native instance preparation failed.", this); return; }
            foreach (var parameter in initialParameters)
                if (!SetBeforeStart(parameter.path, parameter.value))
                    Debug.LogWarning("Maru rejected initial parameter: " + parameter.path, this);
            if (recordTimings && nativeTicks == null)
            {
                nativeTicks = new long[TimingCapacity];
                callbackTicks = new long[TimingCapacity];
                callbackFrames = new int[TimingCapacity];
            }
            Volatile.Write(ref timingCount, 0);
            // A small silent stereo clip supplies Unity's source clock. It contains
            // no synthesis and is allocated only on the main thread.
            if (module.InputChannels == 0)
            {
                clockClip = AudioClip.Create("Maru source clock", 128, 2, SampleRate, false);
                source.clip = clockClip; source.loop = true; source.spatialBlend = 0;
            }
            Interlocked.Exchange(ref active, 1);
            source.Play();
        }
        bool SetBeforeStart(string path, double value)
        {
            int id = Module.ParameterIndex(path);
            return id >= 0 && Module.Set(instance, (uint)id, value) != 0;
        }
        // Main-thread APIs. Resolve/cache IDs in game components' Start/OnEnable.
        public int ParameterIndex(string path) => Module.ParameterIndex(path);
        public bool SetParameter(int id, double value) =>
            Ready && id >= 0 && Module.Set(instance, (uint)id, value) != 0;
        public double GetParameter(int id) => Ready && id >= 0 ? Module.Get(instance, (uint)id) : double.NaN;
        public bool SetParameter(string path, double value) =>
            Ready && SetBeforeStart(path, value);
        // Main-thread snapshot of scalar targets for an Editor development restart.
        public void CaptureParameters()
        {
            if (!Ready) return;
            var parameters = Module.Parameters;
            var values = new Parameter[parameters.Length];
            for (int i = 0; i < values.Length; ++i)
                values[i] = new Parameter { path = parameters[i].path, value = (float)GetParameter(parameters[i].index) };
            initialParameters = values;
        }
        // Preset projection comes from the module, applied on the main thread.
        // Scalar targets are independent; this is not an atomic preset swap.
        public bool ApplyPreset(string id)
        {
            if (!Ready) return false;
            foreach (var preset in Module.Presets)
            {
                if (preset.id != id) continue;
                var values = new Parameter[Module.Parameters.Length];
                for (int i = 0; i < values.Length; ++i)
                {
                    var parameter = Module.Parameters[i];
                    float value = parameter.initial;
                    foreach (var entry in preset.values)
                        if (entry.path == parameter.path) { value = entry.value; break; }
                    values[i] = new Parameter { path = parameter.path, value = value };
                }
                bool accepted = true;
                foreach (var value in values) accepted &= SetBeforeStart(value.path, value.value);
                if (accepted) initialParameters = values;
                return accepted;
            }
            return false;
        }
        public bool ScheduleNote(int note, float velocity, ulong frame, uint durationFrames) =>
            Ready && note >= 0 && note <= 127 &&
            Module.Note(instance, (uint)note, velocity, frame, durationFrames) != 0;
        public bool PlayNote(int note, float velocity, float seconds, float leadSeconds = 0.03f)
        {
            if (!Ready || note < 0 || note > 127 || float.IsNaN(seconds) ||
                float.IsInfinity(seconds) || seconds <= 0 || seconds > 60 ||
                float.IsNaN(leadSeconds) || float.IsInfinity(leadSeconds) || leadSeconds < 0 || leadSeconds > 60)
                return false;
            return ScheduleNote(note, velocity,
                Frame + (ulong)(leadSeconds * SampleRate), Math.Max(1u, (uint)(seconds * SampleRate)));
        }
        // Copies recorded durations in Stopwatch ticks (oldest first). Read after
        // disabling the component, or accept a racing latest entry.
        public int CopyTimings(long[] native, long[] callback, int[] frames)
        {
            if (nativeTicks == null) return 0;
            int count = Math.Min(TimingCount, TimingCapacity);
            int start = TimingCount - count;
            for (int i = 0; i < count && i < native.Length; ++i)
            {
                int slot = (start + i) % TimingCapacity;
                native[i] = nativeTicks[slot]; callback[i] = callbackTicks[slot]; frames[i] = callbackFrames[slot];
            }
            return Math.Min(count, native.Length);
        }
        protected unsafe void OnAudioFilterRead(float[] data, int channels)
        {
            long entered = Stopwatch.GetTimestamp(), native = 0;
            Interlocked.Increment(ref readers);
            try
            {
                // Disable closes admission before destruction; callbacks entering
                // after the reader drain see active=0 and never touch the handle.
                bool ok = false;
                if (Volatile.Read(ref active) != 0 && channels == 2 && data.Length % 2 == 0)
                    fixed (float* buffer = data)
                    {
                        ProcessMarker.Begin();
                        long before = Stopwatch.GetTimestamp();
                        ok = Module.Process(instance, buffer, buffer, (uint)(data.Length / 2)) != 0;
                        native = Stopwatch.GetTimestamp() - before;
                        ProcessMarker.End();
                    }
                if (!ok)
                {
                    Array.Clear(data, 0, data.Length);
                    if (Volatile.Read(ref active) != 0) Interlocked.Increment(ref processFailures);
                }
                var ring = nativeTicks;
                if (ring != null && recordTimings)
                {
                    int slot = timingCount % TimingCapacity;
                    ring[slot] = native;
                    callbackFrames[slot] = data.Length / Math.Max(1, channels);
                    callbackTicks[slot] = Stopwatch.GetTimestamp() - entered;
                    Volatile.Write(ref timingCount, timingCount + 1);
                }
            }
            finally { Interlocked.Decrement(ref readers); }
        }
        void StopNative()
        {
            Interlocked.Exchange(ref active, 0);
            source.Stop();
            var wait = new SpinWait();
            while (Volatile.Read(ref readers) != 0) wait.SpinOnce();
            if (instance != IntPtr.Zero) Module.Destroy(instance);
            instance = IntPtr.Zero;
            if (clockClip != null) { source.clip = null; Destroy(clockClip); clockClip = null; }
        }
        void ConfigurationChanged(bool changed) { StopNative(); StartNative(); }
        protected virtual void OnDisable()
        {
            AudioSettings.OnAudioConfigurationChanged -= ConfigurationChanged;
            StopNative();
        }
    }
}
