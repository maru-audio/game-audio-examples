using Maru.GameAudio.Modules;
using UnityEngine;

namespace Maru.GameAudio
{
    [RequireComponent(typeof(EngineSynthSource))]
    public sealed class EngineSynthDemo : MonoBehaviour
    {
        public Camera viewCamera;
        public Transform[] cars;
        public string[] carPresets = { "hatchback", "v8", "rally" };
        public int selectedCar, selectedView;
        public bool autoLap = true, sound;
        public float rpm = 900, throttle, speed, distance = 0.1f;
        public int gear = 1;
        public int driveMode = 1;
        public bool pedalCycle, manualGears, developerTools;
        public float brake, cycleSeconds = 18, cycleVariation = 0.35f;
        public int cycleSeed = 4817;
        public string presetOverride = "";
        [SerializeField, HideInInspector] int appliedCar = -1;
        [SerializeField, HideInInspector] string appliedPreset = "";
        public EngineSynthSource Source { get; private set; }
        public string Error { get; private set; }
        public string CyclePhase => gestures.Phase;
        public float CycleProgress => gestures.Progress;
        public float GasPressure { get; private set; }
        public float BrakePressure { get; private set; }
        public float TrackProgress { get; private set; }
        public bool PointerGas, PointerBrake, TextEntry;
        public bool InterfaceVisible = true;
        public bool KeyboardEnabled { get; set; } = true;
        readonly EngineSynthPedalCycle gestures = new EngineSynthPedalCycle();
        readonly EngineSynthShowroomUI ui = new EngineSynthShowroomUI();
        EngineSynthShowroomPresentation presentation;
        bool cycleWasRunning;
        float keyboardGas, keyboardBrake;

        void OnEnable()
        {
            Source = GetComponent<EngineSynthSource>();
            appliedCar = -1; appliedPreset = "";
            gestures.Reset((uint)cycleSeed);
            if (presentation == null) presentation = new EngineSynthShowroomPresentation();
            presentation.Prepare(this);
        }
        void OnDisable()
        {
            PointerGas = PointerBrake = false;
            if (viewCamera != null) viewCamera.rect = new Rect(0, 0, 1, 1);
        }
        void OnDestroy() { presentation?.Dispose(); }
        void OnApplicationFocus(bool focused)
        {
            if (!focused) { PointerGas = PointerBrake = false; keyboardGas = keyboardBrake = 0; }
        }
        public string PresetId => string.IsNullOrEmpty(presetOverride) ? carPresets[selectedCar] : presetOverride;
        public string PresetName
        {
            get
            {
                if (Source != null) foreach (var preset in Source.Module.Presets)
                    if (preset.id == PresetId) return preset.name;
                return PresetId;
            }
        }
        public void SelectCar(int index)
        {
            selectedCar = Mathf.Clamp(index, 0, carPresets.Length - 1);
            presetOverride = "";
            appliedCar = -1;
        }
        public void SelectPreset(string id)
        {
            for (int i = 0; i < carPresets.Length; ++i)
                if (carPresets[i] == id) selectedCar = i;
            presetOverride = id;
            appliedPreset = "";
            pedalCycle = autoLap = false;
            keyboardGas = keyboardBrake = 0;
            PointerGas = PointerBrake = false;
            if (Source == null) return;
            foreach (var preset in Source.Module.Presets)
                if (preset.id == id) foreach (var value in preset.values)
                {
                    switch (value.path)
                    {
                        case "drive.mode": autoLap = value.value == 2; driveMode = value.value == 0 ? 0 : 1; break;
                        case "drive.gearbox": manualGears = value.value == 1; break;
                        case "car.rpm": rpm = value.value; break;
                        case "car.throttle": throttle = value.value; break;
                        case "car.brake": brake = value.value; break;
                        case "car.speed": speed = value.value; break;
                        case "car.gear": gear = Mathf.RoundToInt(value.value); break;
                        case "listener.view": selectedView = Mathf.RoundToInt(value.value); break;
                        case "listener.distance": distance = value.value; break;
                    }
                }
        }
        public void RestartCycle()
        {
            gestures.Reset((uint)cycleSeed);
            pedalCycle = true; autoLap = false; driveMode = 1;
        }
        public void ResetPedals()
        {
            pedalCycle = autoLap = false;
            throttle = brake = keyboardGas = keyboardBrake = 0;
            rpm = 900; speed = 0; gear = 1;
            PointerGas = PointerBrake = false;
        }
        public MaruGameParameter Parameter(string path)
        {
            if (Source != null) foreach (var parameter in Source.Module.Parameters)
                if (parameter.path == path) return parameter;
            return null;
        }
        bool GameHasKeyboard
        {
            get
            {
#if UNITY_EDITOR
                var window = UnityEditor.EditorWindow.focusedWindow;
                return Application.isFocused && window != null && window.GetType().Name == "GameView";
#else
                return Application.isFocused;
#endif
            }
        }
        void Keyboard()
        {
            if (!KeyboardEnabled || Application.isBatchMode || !GameHasKeyboard || TextEntry) return;
            if (Input.GetKeyDown(KeyCode.M)) sound = !sound;
            if (Input.GetKeyDown(KeyCode.C)) selectedView = (selectedView + 1) % 4;
            if (Input.GetKeyDown(KeyCode.F1)) developerTools = !developerTools;
            if (Input.GetKeyDown(KeyCode.Tab)) InterfaceVisible = !InterfaceVisible;
            if (Input.GetKeyDown(KeyCode.Space)) { pedalCycle = !pedalCycle; if (pedalCycle) RestartCycle(); }
            if (Input.GetKeyDown(KeyCode.R)) ResetPedals();
            for (int i = 0; i < Mathf.Min(3, carPresets.Length); ++i)
                if (Input.GetKeyDown((KeyCode)((int)KeyCode.Alpha1 + i)) || Input.GetKeyDown((KeyCode)((int)KeyCode.Keypad1 + i))) SelectCar(i);
            if (Input.GetKeyDown(KeyCode.E)) { manualGears = true; gear = Mathf.Min(6, gear + 1); }
            if (Input.GetKeyDown(KeyCode.Q)) { manualGears = true; gear = Mathf.Max(0, gear - 1); }
        }
        void Update()
        {
            if (Source == null) Source = GetComponent<EngineSynthSource>();
            GetComponent<AudioSource>().mute = !sound;
            if (!InterfaceVisible) PointerGas = PointerBrake = false;
            Keyboard();
            if (!Source.Ready) return;
            if (selectedCar < 0 || selectedCar >= carPresets.Length || cars == null ||
                selectedCar >= cars.Length || cars[selectedCar] == null)
            { Error = "Assign a scene car transform for each primary preset."; return; }
            if (appliedCar != selectedCar || appliedPreset != PresetId)
            {
                if (!Source.ApplyPreset(PresetId)) { Error = "Preset unavailable: " + PresetId; return; }
                appliedCar = selectedCar; appliedPreset = PresetId;
            }
            if (pedalCycle && !cycleWasRunning) gestures.Reset((uint)cycleSeed);
            cycleWasRunning = pedalCycle;
            bool gasKey = KeyboardEnabled && !Application.isBatchMode && GameHasKeyboard && !TextEntry && (Input.GetKey(KeyCode.W) || Input.GetKey(KeyCode.UpArrow));
            bool brakeKey = KeyboardEnabled && !Application.isBatchMode && GameHasKeyboard && !TextEntry && (Input.GetKey(KeyCode.S) || Input.GetKey(KeyCode.DownArrow));
            if (gasKey || brakeKey || PointerGas || PointerBrake)
            { pedalCycle = autoLap = false; driveMode = 1; }
            keyboardGas = Mathf.MoveTowards(keyboardGas, gasKey || PointerGas ? 1 : 0, Time.unscaledDeltaTime * 2.5f);
            keyboardBrake = Mathf.MoveTowards(keyboardBrake, brakeKey || PointerBrake ? 1 : 0, Time.unscaledDeltaTime * 3.5f);
            if (pedalCycle)
            {
                gestures.Step(Time.unscaledDeltaTime, cycleSeconds, cycleVariation);
                GasPressure = gestures.Gas; BrakePressure = gestures.Brake;
            }
            else { GasPressure = Mathf.Max(throttle, keyboardGas); BrakePressure = Mathf.Max(brake, keyboardBrake); }
            if (BrakePressure > 0.02f) GasPressure = 0;
            int mode = autoLap ? 2 : pedalCycle ? 1 : Mathf.Clamp(driveMode, 0, 1);
            // The inset is an illustration, not exported vehicle telemetry.
            if (autoLap) TrackProgress = Mathf.Repeat(TrackProgress + Time.unscaledDeltaTime / 24f, 1);
            bool ok = Source.SetParameter("drive.mode", mode);
            ok &= Source.SetParameter("listener.view", selectedView);
            ok &= Source.SetParameter("listener.distance", distance);
            ok &= Source.SetParameter("car.rpm", rpm);
            ok &= Source.SetParameter("car.throttle", GasPressure);
            ok &= Source.SetParameter("car.brake", BrakePressure);
            ok &= Source.SetParameter("car.speed", speed);
            ok &= Source.SetParameter("car.gear", gear);
            ok &= Source.SetParameter("drive.gearbox", manualGears ? 1 : 0);
            Error = ok ? null : "A control was rejected. Check the exported module schema.";
            presentation.PositionCamera(this);
        }
        void OnGUI()
        {
            if (!InterfaceVisible) return;
            var input = Event.current;
            if (!TextEntry && input.type == EventType.KeyDown &&
                (input.keyCode == KeyCode.Space || input.keyCode == KeyCode.Tab)) input.Use();
            ui.Draw(this);
        }
    }
}
