# Maru game audio for Unity

Development integration, not a qualified release. Measured so far in the
Unity 6 Editor on macOS Apple silicon. The project folder's `Plugins`
can also hold a Windows x64 library (`Windows/x86_64`), an iOS device library
(`iOS`, linked into the app) and an Android ARM64 library
(`Android/arm64-v8a`); a platform is included only when its folder is
present. Those libraries are compiled, not yet measured in a Unity player on
their platform. For Android, choose **ARM64** under **Player → Other Settings →
Target Architectures**; iOS builds use the **Device SDK**.

## Import

1. Unzip and drag the `Maru` folder into your project's `Assets` folder. It
   holds the shared `GameAudio` runtime and one folder for your Maru project:
   a single native library with every module the project uses, one component
   per module and each module's `Modules/<slug>.json`. Re-exporting the project
   replaces that folder; scene references survive because file GUIDs are stable.
   Use one Maru project per Unity project.
2. Wait for the script compile to finish. Each native library's platform
   settings come preset in its `.meta` file, one platform per library; you do
   not need to edit the Plugin Inspector.
3. Check **Project Settings → Audio → Default Speaker Mode** is **Stereo**.

## Make a sound

1. Create an empty GameObject and choose **Add Component → Maru → <module>**.
   An AudioSource is added automatically.
2. For an instrument (no audio input), press Play: the component drives the
   AudioSource itself. For an effect, give the AudioSource a stereo clip and
   enable **Play On Awake** and **Loop**.
3. Select the GameObject in Play mode. The Inspector shows every module
   control live, plus frame, late events and failed callbacks.

Evolving Environment also adds **Maru → Create Evolving Environment Scene**:
four landmarks, click one in Play mode to play a note.

Engine Synth adds **Maru → Create Engine Synth Scene**. Enter Play mode,
enable **Sound** in the Game view, and select **Hot hatch**, **V8 muscle** or
**Turbo boxer rally car**. The car buttons apply the module's factory presets;
the camera buttons move the camera and change its **Exhaust**, **Engine bay**,
**Cabin** or **Pass-by** listening perspective. Sliders control RPM, throttle,
gear, speed (km/h) and the module's normalized listener distance. **Auto lap**
is enabled by default and lets the module drive its own engine. A small track
preview animates a car during Auto lap and pauses during manual control. It is
illustrative, not exported vehicle telemetry. Models stay parked: this is a sound
showroom, with module-owned car and pass-by audio, rather than a driving game.
The scene starts muted and uses Unity's stock controls without input packages.

For a real vehicle, attach **Engine Synth Driver** to an Engine Synth source
and write its RPM, throttle, gear and speed fields from your controller.
It selects **Game** mode and forwards telemetry on the main thread. Disable
the showroom component when attaching a gameplay driver to the same source.
The native Processor owns synthesis and smoothing; neither host component
simulates vehicle physics. Parameter ranges come from `Modules/engine-synth.json`.
Save the scene to retain Inspector settings.

## Control from gameplay

```csharp
using Maru.GameAudio;

var audio = GetComponent<MaruGameSource>();   // any generated module component
int tempo = audio.ParameterIndex("music.tempo");   // resolve once
audio.SetParameter(tempo, 96);                      // physical units, main thread
audio.PlayNote(74, 0.8f, 0.4f);                     // 30 ms default lead time
bool applied = audio.ApplyPreset("preset-id");    // generated factory preset ID
```

Parameter paths, ranges and units are listed in `Modules/<slug>.json`.
Values are lock-free targets applied at 128-frame boundaries. Notes are
scheduled on the rendered sample clock; a note scheduled too late still plays
at the next boundary and increments **Late events**.
`ApplyPreset` resets unspecified parameters to schema defaults and retains the
chosen values for source reactivation. It applies scalar targets independently;
it is not an atomic preset/state swap and does not clear DSP tails.

## Limits

Stereo only. One native library per project and platform; every module in it
can play at once, up to 32 instances per module (a capacity, not a CPU budget). Tick **Record Timings** on a component
to collect per-callback native process times (`CopyTimings`). Unity Web is not
supported by this package.


## Engine Synth showroom controls

The saved showroom has a scaled dashboard, a dedicated car view and large gas
and brake pads. Click the Game view for keyboard input. Use W/Up for gas,
S/Down for brake, 1–3 or keypad 1–3 for cars, C for cameras, Space for the curved
pedal cycle, M for sound, Q/E for manual gears, R to release pedals, F1 for
Tools and Tab to hide the interface. Brake overrides gas.

Pedals and the animated cycle drive the module's existing Drive mode. Adjust
cycle duration and variation on the dashboard; repeat its seed in Tools for a
controlled comparison. Auto lap runs inside the Processor and is labelled AUTO.
Tools also exposes fixed telemetry inputs, held pedal pressures, listening
distance, native callback diagnostics and schema-derived sound parameters.
The factory preset browser reads the exported module's presets. Display models
remain parked; the Cabin button selects cabin acoustics with a clear exterior
camera angle. Sound stays off until you enable it.
