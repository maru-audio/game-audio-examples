# Maru Engine Synth for Unreal

This plugin plays one canonical Maru module, **com.maruaudio.engine-synth**, as an
Unreal audio source. The sound is the module's compiled Processor, the same
bytes as every other Maru build; Unreal supplies buffers, lifecycle and controls.

## Install

Copy this folder to a C++ project's `Plugins/MaruGameAudio`, enable
**Maru Game Audio** and build the project's macOS arm64 Editor target (or open
the project and accept the rebuild). Other platforms fail the build explicitly.

## Use

Add **Maru Engine Synth** (`MaruEngineSynthComponent`) to an Actor. Its Blueprint functions
are generated from the module's declaration: one typed **Set**/**Get** pair per
control (enums become Blueprint enums, ranges and units are in each tooltip),
and **Apply Preset** with the module's 16 factory presets. Every call returns
an explicit result; nothing is clamped silently. Auto-activation is off: tick
**Apply Initial Preset** or fill Initial Parameters, then call **Start**.

## Engine Synth in a game

For a real vehicle, add **Maru Engine Synth Driver** beside the source and
write its RPM, Throttle, Gear, Speed (km/h) and Brake every frame; it selects
the module's Game mode and holds values inside the declared ranges.

For the showroom demo, set a map's GameMode Override to **Maru Engine Synth Demo
Game Mode** (or place **Maru Engine Synth Showroom Car**) and press Play. The
demo starts muted: press **M** to hear it (M again mutes). The car stays
parked; the module's Drive mode turns the pedals into RPM, speed and shifts.
W / Up gas, S / Down brake (brake wins), 1-3 cars, C listening perspective
(exhaust, engine bay, cabin, pass-by) with a matching camera, Space Auto lap,
Q / E manual gears, R release. Untick **Start Muted** on the car to launch
with sound.

The source is stereo and spatialization defaults off because the module owns
its own listening perspective. Recreate the component after a sample-rate or
device change. Forced plugin unload and Live Coding while sources play are
unsupported. Named game-bank Events/RTPCs/States/Switches, Code Sequencer
composition and MetaSound nodes are not part of this plugin.

See source-export.json for the exact artifact identity, the generated API and
the qualification record; module.json lists every control with its range.
