using System;

namespace Maru.GameAudio
{
    // Physical parameter units come from the module's generated module.json.
    public sealed class MaruGameParameter
    {
        public int index; public string path, label, group, type;
        public float min, max, initial; public string[] options;
    }

    public sealed class MaruGamePreset
    {
        public string id, name;
        public MaruGameSource.Parameter[] values;
    }

    // One generated subclass per module resolves its identity in the project's
    // shared native library. Bindings stay explicit for IL2CPP retention.
    public abstract class MaruGameModule
    {
        public abstract string Id { get; }
        public abstract string Library { get; }
        public abstract int InputChannels { get; }
        public abstract MaruGameParameter[] Parameters { get; }
        public abstract MaruGamePreset[] Presets { get; }
        public abstract uint AbiVersion();
        public abstract IntPtr ModuleId();
        public abstract uint ParameterCount();
        public abstract int ParameterIndex(string path);
        public abstract IntPtr Create(double sampleRate);
        public abstract void Destroy(IntPtr instance);
        public abstract int Set(IntPtr instance, uint index, double value);
        public abstract double Get(IntPtr instance, uint index);
        public abstract ulong Frame(IntPtr instance);
        public abstract ulong LateEvents(IntPtr instance);
        public abstract int Note(IntPtr instance, uint note, double velocity, ulong frame, uint durationFrames);
        public abstract unsafe int Process(IntPtr instance, float* input, float* output, uint frames);
    }
}
