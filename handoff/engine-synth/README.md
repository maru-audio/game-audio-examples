# engine-synth: Maru game handoff

Everything a game team, or a coding agent in their repository, needs to wire
these sounds in. Generated from module metadata; do not edit by hand.

| File | For |
| --- | --- |
| `MARU.md` | Coding agents: how to wire each sound to gameplay |
| `spec.md`, `spec.json` | Every control with type, range, unit, default and description |
| `unity/` | C# typed controls (also inside the Unity export) |
| `cpp/` | Header-only C++ over `maru_game.h`, plus a facade for Unreal's component |
| `unreal/` | Blueprint-callable binding, when the Unreal generator is present |
| `godot/` | GDScript typed controls |
| `web/` | TypeScript typed controls for a browser module player |
| `snippets/` | The quick starts below, one file per engine |

## Engine Synth

### Unity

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

### Unreal (C++)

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

### Godot

```gdscript
extends Node

@export var sound: Node # a MaruGameSource node playing Engine Synth
var rpm := 900.0 # 600–9000 rpm
var throttle := 0.0 # 0–1 fraction
var controls: EngineSynthControls

func _ready() -> void:
	controls = EngineSynthControls.new(sound)
	controls.drive_mode = EngineSynthControls.DriveMode.GAME

func _process(_delta: float) -> void:
	controls.car_rpm = rpm
	controls.car_throttle = throttle
```

### Browser

```ts
import { createModulePlayer } from "@maruaudio/module-player"
import { EngineSynthControls, EngineSynthDriveMode } from "./engine-synth"

// definition: the module declaration; releaseUrl: its published browser Release.
const player = createModulePlayer({ definition, releaseUrl })
await player.start() // after a user gesture
const sound = new EngineSynthControls(player)
sound.driveMode = EngineSynthDriveMode.Game

function frame() {
  sound.carRpm = game.rpm // 600–9000 rpm
  sound.carThrottle = game.throttle // 0–1 fraction
  requestAnimationFrame(frame)
}
requestAnimationFrame(frame)
```
