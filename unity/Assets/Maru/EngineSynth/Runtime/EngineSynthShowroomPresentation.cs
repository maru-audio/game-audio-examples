using System.Collections.Generic;
using UnityEngine;

namespace Maru.GameAudio
{
    // Scene presentation only; acoustics remain authored Processor parameters.
    public sealed class EngineSynthShowroomPresentation
    {
        readonly List<Material> materials = new List<Material>();
        GameObject stage;
        static readonly Color[] Paint = { new Color(0.72f, 0.83f, 0.36f), new Color(0.73f, 0.29f, 0.16f), new Color(0.25f, 0.52f, 0.78f) };
        public static Color PaintColor(int car) => Paint[Mathf.Clamp(car, 0, Paint.Length - 1)];
        Material Material(Color color, float smoothness = 0.35f)
        {
            var shader = UnityEngine.Rendering.GraphicsSettings.currentRenderPipeline == null
                ? Shader.Find("Standard") : Shader.Find("Universal Render Pipeline/Lit") ?? Shader.Find("HDRP/Lit");
            var material = new Material(shader) { color = color };
            if (material.HasProperty("_Smoothness")) material.SetFloat("_Smoothness", smoothness);
            if (material.HasProperty("_Glossiness")) material.SetFloat("_Glossiness", smoothness);
            materials.Add(material);
            return material;
        }
        GameObject Part(Transform parent, string name, Vector3 position, Vector3 scale, Material material, PrimitiveType shape = PrimitiveType.Cube)
        {
            var part = GameObject.CreatePrimitive(shape);
            part.name = name; part.transform.SetParent(parent, false);
            part.transform.localPosition = position; part.transform.localScale = scale;
            part.GetComponent<Renderer>().sharedMaterial = material;
            var collider = part.GetComponent<Collider>();
            if (collider != null) Object.Destroy(collider);
            return part;
        }
        public void Prepare(EngineSynthDemo demo)
        {
            if (stage != null || demo.cars == null) return;
            stage = new GameObject("Showroom presentation");
            var rubber = Material(new Color(0.035f, 0.045f, 0.055f), 0.1f);
            var glass = Material(new Color(0.075f, 0.13f, 0.17f), 0.8f);
            var metal = Material(new Color(0.45f, 0.50f, 0.54f), 0.7f);
            var floorMaterial = Material(new Color(0.075f, 0.09f, 0.10f), 0.1f);
            var floor = GameObject.Find("Showroom floor");
            if (floor != null) floor.GetComponent<Renderer>().sharedMaterial = floorMaterial;
            RenderSettings.ambientMode = UnityEngine.Rendering.AmbientMode.Flat;
            RenderSettings.ambientLight = new Color(0.52f, 0.57f, 0.63f);
            foreach (var light in Object.FindObjectsByType<Light>(FindObjectsSortMode.None))
            { light.intensity = 1.25f; light.color = new Color(1, 0.95f, 0.85f); light.shadows = LightShadows.Soft; }
            for (int i = 0; i < demo.cars.Length; ++i)
            {
                var car = demo.cars[i];
                if (car == null) continue;
                var paint = Material(PaintColor(i), 0.6f);
                foreach (var renderer in car.GetComponentsInChildren<Renderer>())
                    renderer.sharedMaterial = renderer.name == "Wheel" ? rubber : renderer.name == "Roof" ? glass : paint;
                var details = new GameObject("Showroom details").transform;
                details.SetParent(stage.transform, false); details.position = car.position;
                Part(details, "Display plinth", new Vector3(0, 0.015f, 0), new Vector3(6, 0.025f, 6), floorMaterial, PrimitiveType.Cylinder);
                Part(details, "Grille", new Vector3(0, 0.55f, 2.02f), new Vector3(0.85f, 0.22f, 0.03f), rubber);
                Part(details, "Rear bumper", new Vector3(0, 0.4f, -2.02f), new Vector3(1.65f, 0.12f, 0.08f), rubber);
                Part(details, "Exhaust", new Vector3(0.65f, 0.3f, -2.12f), new Vector3(0.15f, 0.15f, 0.22f), metal);
                var lamps = Material(new Color(0.92f, 0.93f, 0.74f), 0.7f);
                var tails = Material(new Color(0.9f, 0.10f, 0.055f), 0.6f);
                for (int side = -1; side <= 1; side += 2)
                {
                    Part(details, "Headlamp", new Vector3(side * 0.65f, 0.7f, 2.025f), new Vector3(0.32f, 0.16f, 0.035f), lamps);
                    Part(details, "Tail lamp", new Vector3(side * 0.65f, 0.7f, -2.025f), new Vector3(0.32f, 0.13f, 0.035f), tails);
                    Part(details, "Sill", new Vector3(side * 0.91f, 0.35f, 0), new Vector3(0.05f, 0.12f, 3.6f), rubber);
                }
            }
        }
        public void PositionCamera(EngineSynthDemo demo)
        {
            if (demo.viewCamera == null) return;
            var camera = demo.viewCamera;
            float scale = EngineSynthShowroomUI.Scale;
            float left = demo.InterfaceVisible ? 330 * scale / Screen.width : 0;
            float bottom = demo.InterfaceVisible ? 238 * scale / Screen.height : 0;
            float top = demo.InterfaceVisible ? 100 * scale / Screen.height : 0;
            camera.rect = new Rect(left, bottom, 1 - left, 1 - bottom - top);
            camera.clearFlags = CameraClearFlags.SolidColor;
            camera.backgroundColor = new Color(0.105f, 0.13f, 0.15f);
            camera.fieldOfView = 40;
            camera.nearClipPlane = 0.05f;
            var car = demo.cars[demo.selectedCar];
            Vector3 position;
            switch (demo.selectedView)
            {
                case 1: position = new Vector3(4.5f, 3.4f, 5.5f); break;
                case 2: position = new Vector3(5, 2.5f, -3.5f); break;
                case 3: position = new Vector3(8, 2.3f, 1); break;
                default: position = new Vector3(4.5f, 2.5f, -6.5f); break;
            }
            camera.transform.position = car.TransformPoint(position);
            camera.transform.LookAt(car.TransformPoint(new Vector3(0, 0.7f, 0)));
        }
        public void Dispose()
        {
            if (stage != null) Object.Destroy(stage);
            foreach (var material in materials) if (material != null) Object.Destroy(material);
            materials.Clear();
        }
    }
}
