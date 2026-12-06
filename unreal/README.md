# Engine Synth in Unreal Engine

A C++ project, `MaruEngineSynthDemo`, with the **Maru Game Audio** plugin and a
showroom map. The plugin plays Engine Synth from the project library
`MaruGame_engine_synth.dylib` as an Unreal audio source.

## Run it

1. Install Unreal Engine 5.8.4 and Xcode (the project has C++
   source, so Unreal compiles it on first open).
2. Double-click `MaruEngineSynthDemo.uproject`, or open it from the Epic
   Games Launcher. Accept **Rebuild** when Unreal asks; the first build takes
   a few minutes.
3. The `EngineSynthDemo` map opens. Press **Play**.
4. The car starts muted. Press **M** for sound, hold **W** for gas and **S**
   to brake, **1–3** to change car, **C** to change listening position (the
   camera follows). **Space** toggles Auto lap, **Q**/**E** shift manually.

To build from a terminal instead, set `UE_ROOT` to your Unreal Engine 5.8
folder (the Epic Games Launcher installs it under Epic Games in the Shared
user folder) and run, from this folder:

```sh
"$UE_ROOT/Engine/Build/BatchFiles/Mac/Build.sh" MaruEngineSynthDemoEditor Mac Development -Project="$PWD/MaruEngineSynthDemo.uproject" -architecture=arm64
```

## Add it to your game

Copy `Plugins/MaruGameAudio` into your C++ project's `Plugins` folder, enable
**Maru Game Audio** and rebuild. Add **Maru Engine Synth** to an Actor, or in
C++:

```cpp
#include "MaruEngineSynthComponent.h"

// In your Actor: UPROPERTY() UMaruEngineSynthComponent* Sound, created in the constructor,
// and the game values Rpm, Throttle it updates.
void AMyActor::BeginPlay()
{
    Super::BeginPlay();
    Sound->InitialParameters.Add(TEXT("drive.mode"), 0.0); // Game
    Sound->Start();
}

void AMyActor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Sound->SetCarRpm(Rpm); // 600–9000 rpm
    Sound->SetCarThrottle(Throttle); // 0–1 fraction
}
```

Every control has a typed Blueprint setter generated from the module (for
example **Set Car Rpm**), with its unit and range in the tooltip.
`UMaruEngineSynthDriverComponent` is a ready-made driver: write RPM,
throttle, gear, speed and brake to it each frame. The plugin's
[README](Plugins/MaruGameAudio/README.md) has the details.

## Files

| Path | What it is |
| --- | --- |
| `Plugins/MaruGameAudio/Source/` | The plugin: the generic Maru source component, the generated Engine Synth component and the showroom car |
| `Plugins/MaruGameAudio/Binaries/Mac/MaruGame_engine_synth.dylib` | The compiled module, macOS arm64 |
| `Plugins/MaruGameAudio/ThirdParty/MaruGame/include/` | The C interface (`maru_game.h`) and the module's identity |
| `Content/Maru/EngineSynthDemo.umap` | The showroom map |
| `Source/`, `Config/` | The project module and settings |
| `Scripts/create_demo_map.py` | Recreates the map from the Editor's Python console |
