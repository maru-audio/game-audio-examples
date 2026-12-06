using UnityEngine;

namespace Maru.GameAudio
{
    // Decorative track inset. No vehicle state or audio controls originate here.
    public sealed class EngineSynthTrackView
    {
        static readonly Color Asphalt = new Color(0.19f, 0.24f, 0.26f);

        static Vector2 Point(Rect bounds, float progress)
        {
            float angle = progress * Mathf.PI * 2;
            return bounds.center + new Vector2(Mathf.Cos(angle) * bounds.width * 0.5f,
                Mathf.Sin(angle) * bounds.height * 0.5f);
        }

        static void Line(Vector2 from, Vector2 to, float thickness, Color color)
        {
            var matrix = GUI.matrix;
            Vector2 direction = to - from;
            GUI.matrix = matrix * Matrix4x4.TRS(new Vector3(from.x, from.y, 0),
                Quaternion.Euler(0, 0, Mathf.Atan2(direction.y, direction.x) * Mathf.Rad2Deg), Vector3.one);
            EngineSynthShowroomUI.Fill(new Rect(0, -thickness * 0.5f, direction.magnitude + 1, thickness), color);
            GUI.matrix = matrix;
        }

        public void Draw(EngineSynthDemo demo, Rect panel, GUIStyle caption)
        {
            EngineSynthShowroomUI.Fill(panel, new Color(0.045f, 0.06f, 0.07f, 0.95f));
            GUI.Label(new Rect(panel.x + 16, panel.y + 8, panel.width - 32, 28), "TRACK PREVIEW", caption);
            var road = new Rect(panel.x + 38, panel.y + 52, panel.width - 76, 90);
            const int segments = 80;
            for (int i = 0; i < segments; ++i)
            {
                var a = Point(road, (float)i / segments);
                var b = Point(road, (float)(i + 1) / segments);
                Line(a, b, 19, Asphalt);
                if (i % 4 < 2) Line(a, b, 1, new Color(0.51f, 0.59f, 0.61f));
            }
            Vector2 start = Point(road, 0);
            for (int i = 0; i < 4; ++i)
                EngineSynthShowroomUI.Fill(new Rect(start.x - 9 + i * 5, start.y - 3, 5, 6), i % 2 == 0 ? Color.white : Color.black);
            Vector2 position = Point(road, demo.TrackProgress);
            Vector2 forward = Point(road, demo.TrackProgress + 0.001f) - position;
            var previous = GUI.matrix;
            GUI.matrix = previous * Matrix4x4.TRS(new Vector3(position.x, position.y, 0),
                Quaternion.Euler(0, 0, Mathf.Atan2(forward.y, forward.x) * Mathf.Rad2Deg), Vector3.one);
            EngineSynthShowroomUI.Fill(new Rect(-12, -7, 24, 14), EngineSynthShowroomPresentation.PaintColor(demo.selectedCar));
            EngineSynthShowroomUI.Fill(new Rect(-3, -5, 8, 10), new Color(0.12f, 0.22f, 0.25f));
            EngineSynthShowroomUI.Fill(new Rect(9, -5, 2, 10), Color.white);
            GUI.matrix = previous;
            GUI.Label(new Rect(panel.x + 16, panel.yMax - 37, panel.width - 32, 28),
                demo.autoLap ? "Auto lap · illustrative animation" : "Paused · enable Auto lap to run", caption);
        }
    }
}
