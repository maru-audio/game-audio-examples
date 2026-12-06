# Engine Synth in Unity

A Unity project with one scene, `EngineSynthShowroom`: three cars, a camera
for each listening position, and Engine Synth played by the project library
`MaruGame_engine_synth.dylib`.

## Run it

1. Install Unity 6000.6.12f1 with **Mac Build Support (Mono)**. Other
   Unity 6 versions usually work; this is the one it was checked with.
2. In Unity Hub, choose **Add > Add project from disk** and select this
   `unity` folder. The first open imports and compiles for a minute or two.
3. Open `Assets/EngineSynthShowroom.unity` and press **Play**.
4. The car starts muted. Press **M** for sound, hold **W** for gas and **S**
   to brake, **1–3** to change car, **C** to change listening position.

The showroom starts in Auto lap, where the module drives itself; touching gas
or brake takes over. **Tab** hides the interface and **F1** shows developer
tools.

## Add it to your game

Copy `Assets/Maru` into your project. `Maru/GameAudio` is the shared runtime;
`Maru/EngineSynth` holds the library, the generated `EngineSynthSource`
component and its typed `Controls`. Then, on any GameObject:

```csharp
using Maru.GameAudio.Modules;
using UnityEngine;

public class EngineSynthAudio : MonoBehaviour
{
    public float rpm = 900f; // 600–9000 rpm
    public float throttle = 0f; // 0–1 fraction
    EngineSynthSource sound;

    void Start()
    {
        sound = gameObject.AddComponent<EngineSynthSource>(); // adds its AudioSource
        sound.Controls.DriveMode = EngineSynthDriveMode.Game;
    }

    void Update()
    {
        sound.Controls.CarRpm = rpm;
        sound.Controls.CarThrottle = throttle;
    }
}
```

`EngineSynthSource` adds its own `AudioSource`. The module models the
listening position itself (`listener.view`, `listener.distance`), so leave the
AudioSource 2D, or let Unity spatialize it and keep the module's view on
Exhaust: choose one owner for distance and direction.

## Files

| Path | What it is |
| --- | --- |
| `Assets/Maru/GameAudio/` | Shared runtime: `MaruGameSource` (audio callback, lifecycle) and its Inspector |
| `Assets/Maru/EngineSynth/Runtime/` | Generated bindings (`EngineSynthProject.cs`, `EngineSynthSource.cs`, `EngineSynthControls.cs`) and the showroom scripts |
| `Assets/Maru/EngineSynth/Plugins/macOS/MaruGame_engine_synth.dylib` | The compiled module, macOS arm64 |
| `Assets/Maru/EngineSynth/Editor/EngineSynthScene.cs` | **Maru > Create Engine Synth Scene** rebuilds the showroom |
| `Assets/EngineSynthShowroom.unity` | The scene |
