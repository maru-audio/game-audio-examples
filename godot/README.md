# Engine Synth in Godot

A Godot project with the **Maru** GDExtension in `addons/maru`. The scene
draws a car and plays Engine Synth from the project library `MaruGame_engine_synth.dylib`
through Godot's own mixer.

## Run it

1. Install Godot 4.7.2 (any Godot 4.5 or later).
2. In the Project Manager, choose **Import** and select this folder's
   `project.godot`, then **Run** (F5).
3. The car starts muted. Press **M** for sound, hold **W** for gas and **S**
   to brake, **1–3** to change car, **C** to change listening position.

## Add it to your game

Copy `addons/maru` into your project. Add an `AudioStreamPlayer`, give it a
`MaruGameSource` child, and set the child's **Module Id** to
`com.maruaudio.engine-synth`; its Inspector lists every control and preset.
Then add a script like this one anywhere in the scene and point its `sound`
at that node:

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

`EngineSynthControls` is in the handoff folder at the repository root
(`handoff/engine-synth/godot/`); copy it in for typed controls, or call
`set_parameter("car.rpm", rpm)` on the `MaruGameSource` directly.

## Files

| Path | What it is |
| --- | --- |
| `addons/maru/maru.gdextension` | The extension declaration |
| `addons/maru/bin/` | The extension and the compiled module, macOS arm64 |
| `addons/maru/THIRD-PARTY-godot-cpp.md` | Licence of godot-cpp, which the extension links |
| `engine_synth_demo.tscn`, `engine_synth_demo.gd` | The demo scene and its gameplay script |
