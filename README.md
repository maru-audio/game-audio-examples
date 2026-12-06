# Maru game audio examples

Runnable examples of [Maru](https://maru.audio) procedural audio in game
engines. Each folder is a small project that plays **Engine Synth**, a car
engine built from synthesis, with gas and brake keys and a switch between
listening positions (exhaust, engine bay, cabin, pass-by).

Every engine runs the same compiled Maru sound, `MaruGame_engine_synth.dylib`. Unity,
Unreal and Godot only supply audio buffers and gameplay values; the sound is
identical in all three.

Maru's game engine support is experimental. To use it in your own game,
[write to us](https://maru.audio/contact) with your engine and version, your
target platforms, the sound you want and the gameplay values you can send.

| Engine | Folder | Tested with | Open |
| --- | --- | --- | --- |
| Unity | [`unity/`](unity/README.md) | Unity 6000.6.12f1 | Open the folder in Unity Hub, then the `EngineSynthShowroom` scene |
| Unreal Engine | [`unreal/`](unreal/README.md) | Unreal Engine 5.8.4 | Open `MaruEngineSynthDemo.uproject` and accept the rebuild |
| Godot | [`godot/`](godot/README.md) | Godot 4.7.2 (4.5+ works) | Import `project.godot` in the Project Manager |

**Every demo starts muted.** Press **M** to hear it.

| Key | Does |
| --- | --- |
| M | Sound on or off |
| W or Up | Gas |
| S or Down | Brake (wins over gas) |
| 1, 2, 3 | Hatchback, V8, rally car |
| C | Next listening position |

## Platform

The examples run on **macOS on Apple silicon** (arm64). Windows, Linux,
consoles and mobile are not covered by these projects yet.

## Add it to your own game

Each engine's README has a ten-line integration snippet. The same snippets,
with typed controls for every engine and a spec of all Engine Synth
controls (units, ranges, presets), are in [`handoff/engine-synth/`](handoff/engine-synth/README.md).
A game sends four values it already has, every frame: RPM, throttle, gear and
speed.

## Learn more

- [Procedural car audio](https://maru.audio/blog/procedural-car-audio-in-unity): the walkthrough these projects accompany
- [Game audio with Maru](https://maru.audio/docs/procedural-game-audio): designing sounds for games
- [Engine Synth, from design to game](https://maru.audio/docs/engine-synth-example)
- [Engine Synth on Maru](https://maru.audio/plugins/@maru/engine-synth)

## What is in this repository

The projects are generated from the Maru workspace; please report problems
rather than sending changes to the generated files. `manifest.json` records
the module (com.maruaudio.engine-synth 0.0.1), the library's SHA-256
(`aca60c57f43d0faf979e080abd64861f47bf369e11b23d2f6d640412f796ee94`) and the engines each project was checked with.

Copyright maru-audio, all rights reserved. The repository is source-available
while its licence is decided; see [LICENSE.md](LICENSE.md).
