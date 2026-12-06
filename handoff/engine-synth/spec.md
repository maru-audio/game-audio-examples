# engine-synth: game integration spec

Generated from module metadata (`maru-game-handoff/v1`). Do not edit;
regenerate from the export. `spec.json` holds the same data.

Values are **physical units** as listed; enums take the option index; booleans
take 0 or 1. Setters in the generated wrappers clamp to the range.

## Engine Synth (`engine-synth`)

Module `com.maruaudio.engine-synth` version 0.0.1, a stereo source.
It also accepts scheduled notes (MIDI input).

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

Factory presets: `garage-turbo` (Garage turbo), `hatchback` (Hot hatch), `v8` (V8 muscle), `twin` (Twin-cylinder bike), `six` (Smooth straight six), `idle` (Idle at the line), `far` (Passing in the distance), `rally` (Turbo boxer rally car), `blower` (Supercharged V8), `flatplane` (Flat-plane V8 supercar), `cabin` (Hot hatch, driver's seat), `bay` (Under the bonnet), `trackside` (V8 trackside pass-by), `tunnel` (Flat-plane V8 through a tunnel), `street` (Hot hatch down a city street), `cold` (Cold start).
