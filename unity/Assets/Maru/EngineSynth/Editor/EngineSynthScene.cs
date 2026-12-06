using Maru.GameAudio;
using Maru.GameAudio.Modules;
using UnityEditor;
using UnityEditor.SceneManagement;
using UnityEngine;

public static class EngineSynthScene
{
    public const string ScenePath = "Assets/EngineSynthShowroom.unity";

    [MenuItem("Maru/Create Engine Synth Scene")]
    public static void Create()
    {
        if (!EditorSceneManager.SaveCurrentModifiedScenesIfUserWantsTo()) return;
        BuildScene();
    }

    // Unity -batchmode -executeMethod EngineSynthScene.CreateBatch -quit
    public static void CreateBatch()
    {
        BuildScene();
        EditorSceneManager.SaveScene(EditorSceneManager.GetActiveScene(), ScenePath);
        EditorBuildSettings.scenes = new[] { new EditorBuildSettingsScene(ScenePath, true) };
        AssetDatabase.SaveAssets();
        Debug.Log("[maru-demo] saved " + ScenePath);
    }

    static void BuildScene()
    {
        EditorSceneManager.NewScene(NewSceneSetup.EmptyScene, NewSceneMode.Single);
        var listener = new GameObject("Camera", typeof(Camera), typeof(AudioListener));
        listener.tag = "MainCamera";
        listener.transform.position = new Vector3(0, 2, -5);
        var light = new GameObject("Sun", typeof(Light)).GetComponent<Light>();
        light.type = LightType.Directional;
        light.transform.rotation = Quaternion.Euler(45, -35, 0);
        var floor = GameObject.CreatePrimitive(PrimitiveType.Plane);
        floor.name = "Showroom floor";
        floor.transform.localScale = new Vector3(5, 1, 5);
        var host = new GameObject("Engine Synth", typeof(AudioSource), typeof(EngineSynthSource));
        host.GetComponent<AudioSource>().mute = true;
        var demo = host.AddComponent<EngineSynthDemo>();
        demo.viewCamera = listener.GetComponent<Camera>();
        demo.cars = new Transform[demo.carPresets.Length];
        for (int i = 0; i < demo.cars.Length; ++i)
        {
            var car = new GameObject(demo.carPresets[i]);
            car.transform.position = new Vector3(i * 7, 0, 0);
            demo.cars[i] = car.transform;
            Part(car.transform, "Body", PrimitiveType.Cube, new Vector3(0, 0.6f, 0), new Vector3(1.8f, 0.6f, 4));
            Part(car.transform, "Roof", PrimitiveType.Cube, new Vector3(0, 1.1f, -0.3f), new Vector3(1.5f, 0.5f, 1.7f));
            for (int side = -1; side <= 1; side += 2)
                for (int axle = -1; axle <= 1; axle += 2)
                    Part(car.transform, "Wheel", PrimitiveType.Sphere,
                        new Vector3(side * 0.9f, 0.35f, axle * 1.25f), new Vector3(0.3f, 0.7f, 0.7f));
        }
        Selection.activeGameObject = host;
        Debug.Log("Enter Play mode. Enable Sound, then select cars and camera perspectives in the Game view.");
    }

    static void Part(Transform parent, string name, PrimitiveType shape, Vector3 position, Vector3 scale)
    {
        var part = GameObject.CreatePrimitive(shape);
        part.name = name;
        part.transform.SetParent(parent, false);
        part.transform.localPosition = position;
        part.transform.localScale = scale;
    }
}
