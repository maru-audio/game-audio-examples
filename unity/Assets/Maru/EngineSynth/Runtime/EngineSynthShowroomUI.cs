using UnityEngine;

namespace Maru.GameAudio
{
    // Scaled Game-view controls; the module schema supplies names and ranges.
    public sealed class EngineSynthShowroomUI
    {
        public static float Scale => Mathf.Min(Screen.width / 1440f, Screen.height / 900f);
        static readonly Color Background = new Color(0.045f, 0.06f, 0.07f);
        static readonly Color Panel = new Color(0.085f, 0.105f, 0.12f);
        static readonly Color Muted = new Color(0.61f, 0.68f, 0.71f);
        static readonly Color Accent = new Color(0.77f, 0.91f, 0.41f);
        static readonly Color Red = new Color(0.94f, 0.42f, 0.30f);
        static readonly Color Stroke = new Color(0.20f, 0.25f, 0.27f);
        GUIStyle label, small, title, number, button;
        Vector2 presetsScroll;
        bool allPresets;
        readonly EngineSynthShowroomTools tools = new EngineSynthShowroomTools();
        readonly EngineSynthTrackView track = new EngineSynthTrackView();
        public static void Fill(Rect rect, Color color)
        {
            var previous = GUI.color; GUI.color = color;
            GUI.DrawTexture(rect, Texture2D.whiteTexture); GUI.color = previous;
        }
        static GUIStyle sliderTrack, sliderThumb;
        public static float Slider(Rect rect, float value, float min, float max)
        {
            if (sliderTrack == null)
            {
                sliderTrack = new GUIStyle(GUI.skin.horizontalSlider) { fixedHeight = 12 };
                sliderThumb = new GUIStyle(GUI.skin.horizontalSliderThumb) { fixedWidth = 26, fixedHeight = 32 };
            }
            return GUI.HorizontalSlider(rect, value, min, max, sliderTrack, sliderThumb);
        }
        void Styles()
        {
            if (label != null) return;
            label = new GUIStyle(GUI.skin.label) { fontSize = 18, alignment = TextAnchor.MiddleLeft };
            label.normal.textColor = Color.white;
            small = new GUIStyle(label) { fontSize = 14, wordWrap = true };
            small.normal.textColor = Muted;
            title = new GUIStyle(label) { fontSize = 28, fontStyle = FontStyle.Bold };
            number = new GUIStyle(title) { fontSize = 36 };
            button = new GUIStyle(GUI.skin.button) { fontSize = 17, alignment = TextAnchor.MiddleCenter, wordWrap = true };
            button.normal.background = button.hover.background = button.active.background = Texture2D.whiteTexture;
            button.normal.textColor = button.hover.textColor = button.active.textColor = Color.white;
        }
        bool Button(Rect rect, string text, bool active = false)
        {
            Color previous = GUI.backgroundColor;
            GUI.backgroundColor = active ? new Color(0.26f, 0.37f, 0.19f) : Stroke;
            bool clicked = GUI.Button(rect, text, button);
            GUI.backgroundColor = previous;
            return clicked;
        }
        void Text(Rect rect, string value, GUIStyle style = null) => GUI.Label(rect, value, style ?? label);
        public void Draw(EngineSynthDemo demo)
        {
            Styles();
            float scale = Mathf.Max(0.1f, Scale), width = Screen.width / scale, height = Screen.height / scale;
            var previous = GUI.matrix;
            GUI.matrix = Matrix4x4.TRS(Vector3.zero, Quaternion.identity, new Vector3(scale, scale, 1));
            Header(demo, width);
            Library(demo, height);
            Cameras(demo, width);
            StageCaption(demo, height);
            if (!demo.developerTools) track.Draw(demo, new Rect(width - 326, height - 456, 302, 194), small);
            Pedals(demo, width, height);
            if (!demo.developerTools) demo.TextEntry = false;
            if (demo.developerTools) tools.Draw(demo, new Rect(width - 402, 170, 382, height - 425), button, label, small);
            if (demo.Error != null)
            {
                Fill(new Rect(350, 162, width - 370, 48), new Color(0.4f, 0.12f, 0.1f));
                Text(new Rect(364, 166, width - 398, 40), demo.Error, small);
            }
            GUI.matrix = previous;
        }
        void Header(EngineSynthDemo demo, float width)
        {
            Fill(new Rect(0, 0, width, 100), Background);
            Text(new Rect(24, 11, 580, 40), "Engine Synth showroom", title);
            Text(new Rect(24, 53, 650, 27), "A procedural engine. One sound model, live game controls.", small);
            string status = demo.Source != null && demo.Source.Ready ? "NATIVE ENGINE RUNNING" : "WAITING FOR ENGINE";
            Text(new Rect(width - 610, 22, 300, 36), status, small);
            if (Button(new Rect(width - 302, 22, 132, 52), demo.sound ? "Sound on · M" : "Enable sound", demo.sound)) demo.sound = !demo.sound;
            if (Button(new Rect(width - 156, 22, 132, 52), "Tools · F1", demo.developerTools)) demo.developerTools = !demo.developerTools;
        }
        void Library(EngineSynthDemo demo, float height)
        {
            Fill(new Rect(0, 100, 330, height - 100), Panel);
            Text(new Rect(24, 118, 282, 30), "CHOOSE A CAR", small);
            for (int i = 0; i < demo.carPresets.Length; ++i)
            {
                string name = demo.carPresets[i];
                if (demo.Source != null) foreach (var preset in demo.Source.Module.Presets)
                    if (preset.id == name) { name = preset.name; break; }
                if (Button(new Rect(24, 158 + i * 62, 282, 52), (i + 1) + "   " + name,
                    demo.selectedCar == i && (string.IsNullOrEmpty(demo.presetOverride) || demo.presetOverride == demo.carPresets[i]))) demo.SelectCar(i);
            }
            if (Button(new Rect(24, 354, 282, 44), allPresets ? "Hide factory presets" : "All factory presets ↓", allPresets)) allPresets = !allPresets;
            float y = 420;
            if (allPresets && demo.Source != null)
            {
                var presets = demo.Source.Module.Presets;
                float listHeight = Mathf.Min(240, height - 570);
                presetsScroll = GUI.BeginScrollView(new Rect(24, 410, 282, listHeight), presetsScroll, new Rect(0, 0, 260, presets.Length * 49));
                for (int i = 0; i < presets.Length; ++i)
                    if (Button(new Rect(0, i * 49, 260, 44), presets[i].name, demo.PresetId == presets[i].id)) demo.SelectPreset(presets[i].id);
                GUI.EndScrollView(); y += listHeight;
            }
            Text(new Rect(24, y, 282, 28), "NOW AUDITIONING", small);
            Text(new Rect(24, y + 28, 282, 58), demo.PresetName, new GUIStyle(label) { wordWrap = true, fontSize = 22 });
            Text(new Rect(24, height - 155, 282, 126), "W / ↑   Gas       S / ↓   Brake\n1–3 / keypad   Cars       C   Camera\nSpace   Pedal cycle       Q / E   Gear\nR   Release pedals       Tab   Hide UI\nClick the Game view to use keys.", small);
        }
        void Cameras(EngineSynthDemo demo, float width)
        {
            var parameter = demo.Parameter("listener.view");
            if (parameter?.options == null) return;
            float cell = (width - 390) / parameter.options.Length;
            for (int i = 0; i < parameter.options.Length; ++i)
                if (Button(new Rect(350 + cell * i, 112, cell - 8, 48), parameter.options[i], demo.selectedView == i)) demo.selectedView = i;
        }
        void StageCaption(EngineSynthDemo demo, float height)
        {
            Fill(new Rect(350, height - 326, 450, 68), new Color(0.045f, 0.06f, 0.07f, 0.92f));
            Fill(new Rect(350, height - 326, 4, 68), Accent);
            Text(new Rect(370, height - 321, 410, 32), demo.PresetName, title);
            Text(new Rect(370, height - 287, 410, 24), "Parked sound showroom · Live pedal inputs", small);
        }
        void Pedal(EngineSynthDemo demo, Rect rect, bool gas)
        {
            float value = gas ? demo.GasPressure : demo.BrakePressure;
            Color color = gas ? Accent : Red;
            Fill(rect, Panel);
            Fill(new Rect(rect.x, rect.yMax - 8 - (rect.height - 16) * value, 7, (rect.height - 16) * value), color);
            Text(new Rect(rect.x + 20, rect.y + 8, rect.width - 36, 30), gas ? "GAS" : "BRAKE", small);
            Text(new Rect(rect.x + 20, rect.y + 36, rect.width - 36, 46), demo.autoLap ? "AUTO" : Mathf.RoundToInt(value * 100) + "%", number);
            var hold = new Rect(rect.x + 14, rect.yMax - 64, rect.width - 28, 48);
            var old = GUI.backgroundColor; GUI.backgroundColor = value > 0.01f ? color * 0.65f : Stroke;
            bool pressed = GUI.RepeatButton(hold, gas ? "Hold · W / ↑" : "Hold · S / ↓", button);
            GUI.backgroundColor = old;
            if (gas) demo.PointerGas = pressed; else demo.PointerBrake = pressed;
        }
        void Pedals(EngineSynthDemo demo, float width, float height)
        {
            float y = height - 238;
            Fill(new Rect(330, y, width - 330, 238), Background);
            Pedal(demo, new Rect(350, y + 20, 170, 196), true);
            Pedal(demo, new Rect(532, y + 20, 170, 196), false);
            float x = 722, remaining = width - x - 24;
            if (Button(new Rect(x, y + 18, remaining * 0.58f - 6, 48), demo.pedalCycle ? "Stop pedal cycle · Space" : "Start pedal cycle · Space", demo.pedalCycle))
            { if (demo.pedalCycle) demo.pedalCycle = false; else demo.RestartCycle(); }
            if (Button(new Rect(x + remaining * 0.58f, y + 18, remaining * 0.42f, 48), demo.autoLap ? "Auto lap on" : "Auto lap", demo.autoLap))
            { demo.autoLap = !demo.autoLap; demo.pedalCycle = false; }
            Text(new Rect(x, y + 76, remaining, 30), demo.pedalCycle ? demo.CyclePhase : demo.autoLap ? "Processor runs its repeatable lap" : "Hold a pedal or set pressure in Tools", label);
            Fill(new Rect(x, y + 114, remaining, 5), Stroke);
            Fill(new Rect(x, y + 114, remaining * (demo.pedalCycle ? demo.CycleProgress : 0), 5), Accent);
            Text(new Rect(x, y + 130, remaining, 28), "Cycle " + demo.cycleSeconds.ToString("0") + "s   ·   Variation " + (demo.cycleVariation * 100).ToString("0") + "%", small);
            demo.cycleSeconds = Slider(new Rect(x, y + 166, remaining * 0.55f, 32), demo.cycleSeconds, 6, 42);
            demo.cycleVariation = Slider(new Rect(x + remaining * 0.61f, y + 166, remaining * 0.39f, 32), demo.cycleVariation, 0, 1);
            Text(new Rect(x, y + 193, remaining, 26), "Parked display · Drive mode owns revs and shifts · Brake overrides gas", small);
        }
    }
}
