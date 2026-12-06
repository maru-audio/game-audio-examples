using System.Globalization;
using UnityEngine;

namespace Maru.GameAudio
{
    public sealed class EngineSynthShowroomTools
    {
        Vector2 scroll;
        bool allParameters;
        string seedText = "4817";
        GUIStyle button, label, small;
        void Text(Rect rect, string text, bool muted = false) => GUI.Label(rect, text, muted ? small : label);
        bool Button(Rect rect, string text) => GUI.Button(rect, text, button);
        float Control(float y, string name, float value, float min, float max)
        {
            Text(new Rect(16, y, 310, 26), name + "  " + value.ToString("0.##", CultureInfo.InvariantCulture));
            return EngineSynthShowroomUI.Slider(new Rect(16, y + 30, 312, 32), value, min, max);
        }
        public void Draw(EngineSynthDemo demo, Rect rect, GUIStyle buttonStyle, GUIStyle labelStyle, GUIStyle smallStyle)
        {
            button = buttonStyle; label = labelStyle; small = smallStyle;
            EngineSynthShowroomUI.Fill(rect, new Color(0.065f, 0.08f, 0.09f));
            GUI.BeginGroup(rect);
            Text(new Rect(16, 8, 330, 32), "Developer controls");
            float contentHeight = allParameters && demo.Source != null ? 900 + demo.Source.Module.Parameters.Length * 76 : 920;
            scroll = GUI.BeginScrollView(new Rect(0, 46, rect.width, rect.height - 54), scroll, new Rect(0, 0, rect.width - 24, contentHeight));
            if (Button(new Rect(16, 4, 150, 44), demo.driveMode == 1 ? "● Pedals" : "Pedals"))
            { demo.driveMode = 1; demo.autoLap = demo.pedalCycle = false; }
            if (Button(new Rect(178, 4, 150, 44), demo.driveMode == 0 ? "● Telemetry" : "Telemetry"))
            { demo.driveMode = 0; demo.autoLap = demo.pedalCycle = false; }
            Text(new Rect(16, 56, 312, 52), demo.driveMode == 1 ? "Pedals drive the Processor's car model. RPM and speed are engine-owned." : "Telemetry sends fixed RPM and speed. Brake requires Pedals mode.", true);
            demo.throttle = Control(118, "Held gas pressure", demo.throttle, 0, 1);
            demo.brake = Control(188, "Held brake pressure", demo.brake, 0, 1);
            demo.distance = Control(258, "Listening distance (normalized)", demo.distance, 0, 1);
            GUI.enabled = demo.driveMode == 0 && !demo.pedalCycle && !demo.autoLap;
            demo.rpm = Control(328, "RPM target", demo.rpm, 600, 9000);
            demo.speed = Control(398, "Speed target (km/h)", demo.speed, 0, 240);
            GUI.enabled = true;
            demo.manualGears = GUI.Toggle(new Rect(16, 476, 312, 36), demo.manualGears, "Manual gearbox · Q / E", button);
            if (Button(new Rect(16, 522, 84, 44), "− Gear")) { demo.manualGears = true; demo.gear = Mathf.Max(0, demo.gear - 1); }
            Text(new Rect(116, 522, 100, 44), demo.manualGears ? "Gear " + demo.gear : "Automatic");
            if (Button(new Rect(244, 522, 84, 44), "+ Gear")) { demo.manualGears = true; demo.gear = Mathf.Min(6, demo.gear + 1); }
            Text(new Rect(16, 580, 150, 32), "Cycle seed", true);
            if (!demo.TextEntry) seedText = demo.cycleSeed.ToString(CultureInfo.InvariantCulture);
            GUI.SetNextControlName("CycleSeed");
            seedText = GUI.TextField(new Rect(168, 580, 160, 36), seedText, 10);
            demo.TextEntry = GUI.GetNameOfFocusedControl() == "CycleSeed";
            if (int.TryParse(seedText, out int seed)) demo.cycleSeed = seed;
            if (Button(new Rect(16, 630, 150, 44), "Repeat seed")) demo.RestartCycle();
            if (Button(new Rect(178, 630, 150, 44), "Release · R")) demo.ResetPedals();
            if (demo.Source != null)
            {
                Text(new Rect(16, 686, 312, 50), "Native frames " + demo.Source.Frame + "\nFailed callbacks " + demo.Source.ProcessFailures, true);
                Text(new Rect(16, 742, 312, 54), demo.Source.Module.Library, true);
            }
#if UNITY_EDITOR
            if (Button(new Rect(16, 804, 312, 44), "Select audio source in Inspector")) UnityEditor.Selection.activeGameObject = demo.gameObject;
#endif
            if (Button(new Rect(16, 862, 312, 44), allParameters ? "Hide sound parameters" : "Show all sound parameters")) allParameters = !allParameters;
            if (allParameters && demo.Source != null && demo.Source.Ready)
            {
                float y = 916;
                foreach (var parameter in demo.Source.Module.Parameters)
                {
                    if (parameter.path.StartsWith("car.") || parameter.path.StartsWith("drive.") ||
                        parameter.path == "listener.view" || parameter.path == "listener.distance") continue;
                    float current = (float)demo.Source.GetParameter(parameter.index);
                    float next;
                    if (parameter.options != null && parameter.options.Length > 0)
                    {
                        Text(new Rect(16, y, 312, 26), parameter.label);
                        int index = Mathf.Clamp(Mathf.RoundToInt(current), 0, parameter.options.Length - 1);
                        next = Button(new Rect(16, y + 28, 312, 40), parameter.options[index] + "  →") ? (index + 1) % parameter.options.Length : current;
                    }
                    else next = Control(y, parameter.label, current, parameter.min, parameter.max);
                    if (!Mathf.Approximately(next, current)) demo.Source.SetParameter(parameter.index, next);
                    y += 76;
                }
            }
            GUI.EndScrollView(); GUI.EndGroup();
        }
    }
}
