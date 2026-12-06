# Maru for Godot

This addon plays Maru sounds in Godot 4.5 or later on macOS (Apple silicon).
The sound is the same compiled Maru Processor used everywhere else, running
inside Godot's audio mixer.

## Install

Copy the `addons/maru` folder into your Godot project, keeping its path, and
reopen the project. The editor loads `maru.gdextension` automatically.

Godot 4.7.2 can crash while closing the first time it discovers this addon in
a project. The next start is fine. To avoid it, create
`.godot/extension_list.cfg` in the project folder before opening it, containing
the line `res://addons/maru/maru.gdextension`. The demo project ships with
this file.

## Play a sound

1. Add an **AudioStreamPlayer** (or AudioStreamPlayer2D/3D) to your scene.
2. Add a **MaruGameSource** node as its child.
3. Choose the sound in **Module Id**, a **Preset** if you like, and adjust its
   **Parameters** in the Inspector.

With **Autoplay** on, the sound starts when the scene runs. From GDScript:

```gdscript
@onready var engine: MaruGameSource = $Engine/Maru

func _process(delta):
    engine.set_parameter("car.throttle", Input.get_action_strength("accelerate"))
    engine.set_parameter("listener.view", 2)   # enum choices use their index

func _on_horn():
    engine.play_note(60, 0.8, 0.5)              # note, velocity, seconds
```

Parameter values use the sound's own units (RPM, percent as 0–1, enum index).
Call `start()` and `stop()` to restart the sound; a restart begins with the
current Inspector values. `apply_preset("v8")` applies a factory preset.

## Limits

- Desktop macOS arm64 only. Web, Windows, mobile and consoles need their own builds.
- Playback pitch (`pitch_scale`) must stay at 1.0; other values play silence.
- Effects (sounds that process an input) are not playable as streams yet.
- Positioning a 3D player pans and attenuates the stereo result. A sound's own
  listening controls (for Engine Synth, `listener.view` and
  `listener.distance`) model the source itself; use one or the other per sound.
- One Maru project per Godot project.
