# MARU.md: wiring Maru sounds into this game

Instructions for a coding agent in this game's repository. Generated from the
Maru module metadata for project `engine-synth`; regenerate, never edit.

## Rules

- Each sound is a compiled Maru Processor. Gameplay only sets **controls**:
  named values with a type, range and unit. Never reimplement the sound.
- Use the generated typed wrappers (`<Sound>Controls`). Do not hand-write
  parameter strings or indices; paths in `spec.json` are the stable IDs.
- Values are physical units exactly as listed below. Convert game quantities
  first (see Units). Setters clamp to the range, so a clamp is never a fix for
  a wrong unit.
- Set controls from the game/main thread, at most once per frame per control.
  Never call them from an audio callback.
- Enums take the generated enum, not a string. Integer controls take whole numbers.
- Spatialization, mixing and routing stay with the engine (AudioSource, submix, bus).
- Do not edit generated files (`*Controls.cs`, `Maru*.hpp`, `*_controls.gd`, `web/*.ts`).

## Install

| Engine | Step |
| --- | --- |
| Unity | Copy the export's `Maru` folder into `Assets`. Typed controls: `Maru.GameAudio.Modules.<Sound>Controls`, reached as `<Sound>Source.Controls`. |
| Unreal | Copy the export's `MaruGameAudio` plugin into `Plugins` and add the sound's component (**Maru <Sound>**, or the generic **Maru Game Audio Component** with `cpp/Maru<Sound>.hpp`) to the Actor. |
| Godot | Enable the Maru GDExtension, add a **MaruGameSource** node for the sound, and copy `godot/*.gd` into the project. |
| Browser | Copy `web/*.ts` next to the code that creates a `@maruaudio/module-player` controller. |

## Engine Synth

`engine-synth`, module `com.maruaudio.engine-synth`: a stereo source.

**Quick start.** Set `drive.mode` to **Game** once so it follows the game. Each frame, set `car.rpm` (600–9000 rpm), `car.throttle` (0–1 fraction) from game state. The snippets are in `snippets/engine-synth/` and README.md.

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

**Controls.** Map each gameplay value to the control whose description matches.
Leave the others at their defaults unless the request names them.

| Path | Label | Type | Range | Default | C# / C++ / Blueprint | GDScript | TypeScript | What it does |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `drive.mode` | Mode | enum | Game \| Drive \| Auto lap | Drive | `DriveMode` | `drive_mode` | `driveMode` | Who drives: Game follows RPM, throttle, gear and speed sent from outside, Drive takes the pedals, Auto lap plays a repeatable lap. |
| `car.rpm` | RPM | float | 600–9000 rpm | 900 rpm | `CarRpm` | `car_rpm` | `carRpm` | Engine speed in revolutions per minute: the pitch and pulse rate of the firing; driven by the car model outside Game mode. |
| `car.throttle` | Throttle | float | 0–1 fraction | 0 | `CarThrottle` | `car_throttle` | `carThrottle` | How far the accelerator is pressed: more load, louder and harsher; lifting off brings pops and engine braking. |
| `car.gear` | Gear | int | 0–6 | 1 | `CarGear` | `car_gear` | `carGear` | The selected gear, 0 for neutral; sets how road speed and engine speed relate. |
| `engine.cylinders` | Cylinders | int | 2–8 | 4 | `EngineCylinders` | `engine_cylinders` | `engineCylinders` | How many cylinders fire per cycle, which sets the pulse rate and the character of the burble. |
| `engine.rough` | Roughness | float | 0–1 fraction | 0.37 | `EngineRough` | `engine_rough` | `engineRough` | Uneven firing and cylinder-to-cylinder variation, from smooth to lumpy. |
| `engine.pipe` | Exhaust pipe | float | 0–1 fraction | 0.89 | `EnginePipe` | `engine_pipe` | `enginePipe` | The mid-pipe length, from short to long, which moves where the exhaust resonances fall. |
| `engine.redline` | Redline | float | 4500–9000 rpm | 8200 rpm | `EngineRedline` | `engine_redline` | `engineRedline` | Where the automatic gearbox shifts and the engine stops revving higher. |
| `engine.crackle` | Crackle | float | 0–1 fraction | 0.4 | `EngineCrackle` | `engine_crackle` | `engineCrackle` | How often unburnt fuel pops in the exhaust when you lift off the throttle (afterfire). |
| `listener.distance` | Distance | float | 0–1 fraction | 0.44 | `ListenerDistance` | `listener_distance` | `listenerDistance` | How far away you hear the car: quieter and darker further away. |
| `mix.exhaust` | Exhaust | float | 0–1 fraction | 1 | `MixExhaust` | `mix_exhaust` | `mixExhaust` | Level of the exhaust in the mix. |
| `mix.intake` | Intake | float | 0–1 fraction | 0.45 | `MixIntake` | `mix_intake` | `mixIntake` | Level of the intake roar and induction sounds in the mix. |
| `mix.mechanical` | Mechanical | float | 0–1 fraction | 0.62 | `MixMechanical` | `mix_mechanical` | `mixMechanical` | Level of the valvetrain, block and gearbox noise in the mix. |
| `master.level` | Level | float | 0–1 fraction | 0.7 | `MasterLevel` | `master_level` | `masterLevel` | The overall output level. |
| `car.speed` | Speed | float | 0–300 km/h | 0 km/h | `CarSpeed` | `car_speed` | `carSpeed` | Road speed in km/h, which drives tyre and wind noise and the pass-by Doppler shift. |
| `engine.layout` | Layout | enum | Inline \| V cross-plane \| V flat-plane \| Boxer | V cross-plane | `EngineLayout` | `engine_layout` | `engineLayout` | Inline, cross-plane V (the V8 burble), flat-plane V (a high scream) or boxer (an unequal-header rumble). |
| `engine.induction` | Induction | enum | Natural \| Turbo \| Supercharger | Turbo | `EngineInduction` | `engine_induction` | `engineInduction` | Natural aspiration, a turbo with lag, whistle and blow-off, or a whining supercharger. |
| `engine.muffler` | Muffler | float | 0–1 fraction | 0.91 | `EngineMuffler` | `engine_muffler` | `engineMuffler` | From a straight, loud pipe to a quiet stock muffler. |
| `engine.cold` | Cold start | float | 0–1 fraction | 0 | `EngineCold` | `engine_cold` | `engineCold` | A cold start: the starter cranks and the engine catches to a fast, lumpy idle. |
| `listener.view` | Listener | enum | Exhaust \| Engine bay \| Cabin \| Pass-by | Exhaust | `ListenerView` | `listener_view` | `listenerView` | Where you listen from: behind the exhaust, the engine bay, the cabin or trackside as the car passes. |
| `mix.road` | Road and wind | float | 0–1 fraction | 0 | `MixRoad` | `mix_road` | `mixRoad` | Level of the tyre and wind noise in the mix. |
| `exhaust.header` | Headers | float | 0.3–1.2 m | 0.66 m | `ExhaustHeader` | `exhaust_header` | `exhaustHeader` | Length of the header pipes from each cylinder to the collector, which sets the lowest exhaust resonances. |
| `exhaust.chamber` | Muffler length | float | 0.2–0.9 m | 0.9 m | `ExhaustChamber` | `exhaust_chamber` | `exhaustChamber` | Length of the muffler body, which moves the resonances it adds and absorbs. |
| `exhaust.tail` | Tailpipe | float | 0.15–1.5 m | 1.5 m | `ExhaustTail` | `exhaust_tail` | `exhaustTail` | Length of the tailpipe after the muffler, which sets the last resonance before the sound radiates. |
| `exhaust.bore` | Pipe bore | float | 35–90 mm | 90 mm | `ExhaustBore` | `exhaust_bore` | `exhaustBore` | The pipe's diameter: a wide bore radiates lower and loses less to the walls; a narrow one sounds tighter and more damped. |
| `listener.space` | Space | enum | Open \| Street \| Garage \| Tunnel | Garage | `ListenerSpace` | `listener_space` | `listenerSpace` | The surroundings: open air, a city street, a concrete garage or a tunnel, with their echoes and tail. |
| `mix.space` | Space amount | float | 0–1 fraction | 0.5 | `MixSpace` | `mix_space` | `mixSpace` | How much of the echoes and reverb of the chosen space you hear. |
| `car.brake` | Brake | float | 0–1 fraction | 0 | `CarBrake` | `car_brake` | `carBrake` | How hard the brake is pressed in Drive mode, slowing the car and dropping the revs. |
| `drive.gearbox` | Gearbox | enum | Automatic \| Manual | Automatic | `DriveGearbox` | `drive_gearbox` | `driveGearbox` | Automatic changes gear for you; Manual leaves gear changes to you. |
| `listener.detail` | Detail | enum | Full \| Far | Full | `ListenerDetail` | `listener_detail` | `listenerDetail` | Full models the whole car. Far is a cheaper mono car for distant traffic: one exhaust bank, no cabin, valvetrain, whines or wind, and no echoes or reverb tail of its own. |

**Enums.** `drive.mode`: 0 = Game, 1 = Drive, 2 = Auto lap; `engine.layout`: 0 = Inline, 1 = V cross-plane, 2 = V flat-plane, 3 = Boxer; `engine.induction`: 0 = Natural, 1 = Turbo, 2 = Supercharger; `listener.view`: 0 = Exhaust, 1 = Engine bay, 2 = Cabin, 3 = Pass-by; `listener.space`: 0 = Open, 1 = Street, 2 = Garage, 3 = Tunnel; `drive.gearbox`: 0 = Automatic, 1 = Manual; `listener.detail`: 0 = Full, 1 = Far.

**Presets.** Unity: `sound.ApplyPreset("<id>")`. IDs: `garage-turbo`, `hatchback`, `v8`, `twin`, `six`, `idle`, `far`, `rally`, `blower`, `flatplane`, `cabin`, `bay`, `trackside`, `tunnel`, `street`, `cold`.

## Units

| Unit | Meaning and conversion |
| --- | --- |
| rpm | revolutions per minute; from angular speed in rad/s multiply by 60 / (2π) ≈ 9.549 |
| fraction | 0–1, not percent: divide a 0–100 value by 100 |
| km/h | kilometres per hour; from m/s (Unity, Godot) multiply by 3.6, from Unreal's cm/s multiply by 0.036 |
| m | metres; Unreal units are centimetres, divide by 100 |
| mm | millimetres |

## Check your wiring

1. The sound plays with its defaults before any gameplay code runs.
2. Each live control changes the sound when its game value changes; log the
   value you send once to confirm its unit and range.
3. Nothing is set from an audio callback, and no generated file was edited.
