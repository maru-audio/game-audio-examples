# Generated from com.maruaudio.engine-synth module metadata by the Maru game handoff. Do not edit.
class_name EngineSynthControls
extends RefCounted
## Typed controls for Engine Synth. Values are physical units;
## setters clamp to the declared range.

const MODULE_ID := "com.maruaudio.engine-synth"
const PATHS := {
	"drive_mode": "drive.mode",
	"car_rpm": "car.rpm",
	"car_throttle": "car.throttle",
	"car_gear": "car.gear",
	"engine_cylinders": "engine.cylinders",
	"engine_rough": "engine.rough",
	"engine_pipe": "engine.pipe",
	"engine_redline": "engine.redline",
	"engine_crackle": "engine.crackle",
	"listener_distance": "listener.distance",
	"mix_exhaust": "mix.exhaust",
	"mix_intake": "mix.intake",
	"mix_mechanical": "mix.mechanical",
	"master_level": "master.level",
	"car_speed": "car.speed",
	"engine_layout": "engine.layout",
	"engine_induction": "engine.induction",
	"engine_muffler": "engine.muffler",
	"engine_cold": "engine.cold",
	"listener_view": "listener.view",
	"mix_road": "mix.road",
	"exhaust_header": "exhaust.header",
	"exhaust_chamber": "exhaust.chamber",
	"exhaust_tail": "exhaust.tail",
	"exhaust_bore": "exhaust.bore",
	"listener_space": "listener.space",
	"mix_space": "mix.space",
	"car_brake": "car.brake",
	"drive_gearbox": "drive.gearbox",
	"listener_detail": "listener.detail",
}

## Mode. Who drives: Game follows RPM, throttle, gear and speed sent from outside, Drive takes the pedals, Auto lap plays a repeatable lap. Options: Game | Drive | Auto lap. Default Drive. Path drive.mode.
enum DriveMode { GAME = 0, DRIVE = 1, AUTO_LAP = 2 }
## Layout. Inline, cross-plane V (the V8 burble), flat-plane V (a high scream) or boxer (an unequal-header rumble). Options: Inline | V cross-plane | V flat-plane | Boxer. Default V cross-plane. Path engine.layout.
enum EngineLayout { INLINE = 0, V_CROSS_PLANE = 1, V_FLAT_PLANE = 2, BOXER = 3 }
## Induction. Natural aspiration, a turbo with lag, whistle and blow-off, or a whining supercharger. Options: Natural | Turbo | Supercharger. Default Turbo. Path engine.induction.
enum EngineInduction { NATURAL = 0, TURBO = 1, SUPERCHARGER = 2 }
## Listener. Where you listen from: behind the exhaust, the engine bay, the cabin or trackside as the car passes. Options: Exhaust | Engine bay | Cabin | Pass-by. Default Exhaust. Path listener.view.
enum ListenerView { EXHAUST = 0, ENGINE_BAY = 1, CABIN = 2, PASS_BY = 3 }
## Space. The surroundings: open air, a city street, a concrete garage or a tunnel, with their echoes and tail. Options: Open | Street | Garage | Tunnel. Default Garage. Path listener.space.
enum ListenerSpace { OPEN = 0, STREET = 1, GARAGE = 2, TUNNEL = 3 }
## Gearbox. Automatic changes gear for you; Manual leaves gear changes to you. Options: Automatic | Manual. Default Automatic. Path drive.gearbox.
enum DriveGearbox { AUTOMATIC = 0, MANUAL = 1 }
## Detail. Full models the whole car. Far is a cheaper mono car for distant traffic: one exhaust bank, no cabin, valvetrain, whines or wind, and no echoes or reverb tail of its own. Options: Full | Far. Default Full. Path listener.detail.
enum ListenerDetail { FULL = 0, FAR = 1 }

## The Maru source: a MaruGameSource node, or any Object with set_parameter(path, value) and get_parameter(path).
var source: Object

func _init(maru_source: Object) -> void:
	source = maru_source

## Mode. Who drives: Game follows RPM, throttle, gear and speed sent from outside, Drive takes the pedals, Auto lap plays a repeatable lap. Options: Game | Drive | Auto lap. Default Drive. Path drive.mode.
var drive_mode: DriveMode:
	get:
		return roundi(source.get_parameter("drive.mode")) as DriveMode
	set(value):
		source.set_parameter("drive.mode", float(clampi(value, 0, 2)))

## RPM. Engine speed in revolutions per minute: the pitch and pulse rate of the firing; driven by the car model outside Game mode. Range 600-9000 rpm. Default 900 rpm. Path car.rpm.
var car_rpm: float:
	get:
		return source.get_parameter("car.rpm")
	set(value):
		source.set_parameter("car.rpm", float(clampf(value, 600.0, 9000.0)))

## Throttle. How far the accelerator is pressed: more load, louder and harsher; lifting off brings pops and engine braking. Range 0-1 fraction. Default 0. Path car.throttle.
var car_throttle: float:
	get:
		return source.get_parameter("car.throttle")
	set(value):
		source.set_parameter("car.throttle", float(clampf(value, 0.0, 1.0)))

## Gear. The selected gear, 0 for neutral; sets how road speed and engine speed relate. Range 0-6. Default 1. Path car.gear.
var car_gear: int:
	get:
		return roundi(source.get_parameter("car.gear"))
	set(value):
		source.set_parameter("car.gear", float(clampi(value, 0, 6)))

## Cylinders. How many cylinders fire per cycle, which sets the pulse rate and the character of the burble. Range 2-8. Default 4. Path engine.cylinders.
var engine_cylinders: int:
	get:
		return roundi(source.get_parameter("engine.cylinders"))
	set(value):
		source.set_parameter("engine.cylinders", float(clampi(value, 2, 8)))

## Roughness. Uneven firing and cylinder-to-cylinder variation, from smooth to lumpy. Range 0-1 fraction. Default 0.37. Path engine.rough.
var engine_rough: float:
	get:
		return source.get_parameter("engine.rough")
	set(value):
		source.set_parameter("engine.rough", float(clampf(value, 0.0, 1.0)))

## Exhaust pipe. The mid-pipe length, from short to long, which moves where the exhaust resonances fall. Range 0-1 fraction. Default 0.89. Path engine.pipe.
var engine_pipe: float:
	get:
		return source.get_parameter("engine.pipe")
	set(value):
		source.set_parameter("engine.pipe", float(clampf(value, 0.0, 1.0)))

## Redline. Where the automatic gearbox shifts and the engine stops revving higher. Range 4500-9000 rpm. Default 8200 rpm. Path engine.redline.
var engine_redline: float:
	get:
		return source.get_parameter("engine.redline")
	set(value):
		source.set_parameter("engine.redline", float(clampf(value, 4500.0, 9000.0)))

## Crackle. How often unburnt fuel pops in the exhaust when you lift off the throttle (afterfire). Range 0-1 fraction. Default 0.4. Path engine.crackle.
var engine_crackle: float:
	get:
		return source.get_parameter("engine.crackle")
	set(value):
		source.set_parameter("engine.crackle", float(clampf(value, 0.0, 1.0)))

## Distance. How far away you hear the car: quieter and darker further away. Range 0-1 fraction. Default 0.44. Path listener.distance.
var listener_distance: float:
	get:
		return source.get_parameter("listener.distance")
	set(value):
		source.set_parameter("listener.distance", float(clampf(value, 0.0, 1.0)))

## Exhaust. Level of the exhaust in the mix. Range 0-1 fraction. Default 1. Path mix.exhaust.
var mix_exhaust: float:
	get:
		return source.get_parameter("mix.exhaust")
	set(value):
		source.set_parameter("mix.exhaust", float(clampf(value, 0.0, 1.0)))

## Intake. Level of the intake roar and induction sounds in the mix. Range 0-1 fraction. Default 0.45. Path mix.intake.
var mix_intake: float:
	get:
		return source.get_parameter("mix.intake")
	set(value):
		source.set_parameter("mix.intake", float(clampf(value, 0.0, 1.0)))

## Mechanical. Level of the valvetrain, block and gearbox noise in the mix. Range 0-1 fraction. Default 0.62. Path mix.mechanical.
var mix_mechanical: float:
	get:
		return source.get_parameter("mix.mechanical")
	set(value):
		source.set_parameter("mix.mechanical", float(clampf(value, 0.0, 1.0)))

## Level. The overall output level. Range 0-1 fraction. Default 0.7. Path master.level.
var master_level: float:
	get:
		return source.get_parameter("master.level")
	set(value):
		source.set_parameter("master.level", float(clampf(value, 0.0, 1.0)))

## Speed. Road speed in km/h, which drives tyre and wind noise and the pass-by Doppler shift. Range 0-300 km/h. Default 0 km/h. Path car.speed.
var car_speed: float:
	get:
		return source.get_parameter("car.speed")
	set(value):
		source.set_parameter("car.speed", float(clampf(value, 0.0, 300.0)))

## Layout. Inline, cross-plane V (the V8 burble), flat-plane V (a high scream) or boxer (an unequal-header rumble). Options: Inline | V cross-plane | V flat-plane | Boxer. Default V cross-plane. Path engine.layout.
var engine_layout: EngineLayout:
	get:
		return roundi(source.get_parameter("engine.layout")) as EngineLayout
	set(value):
		source.set_parameter("engine.layout", float(clampi(value, 0, 3)))

## Induction. Natural aspiration, a turbo with lag, whistle and blow-off, or a whining supercharger. Options: Natural | Turbo | Supercharger. Default Turbo. Path engine.induction.
var engine_induction: EngineInduction:
	get:
		return roundi(source.get_parameter("engine.induction")) as EngineInduction
	set(value):
		source.set_parameter("engine.induction", float(clampi(value, 0, 2)))

## Muffler. From a straight, loud pipe to a quiet stock muffler. Range 0-1 fraction. Default 0.91. Path engine.muffler.
var engine_muffler: float:
	get:
		return source.get_parameter("engine.muffler")
	set(value):
		source.set_parameter("engine.muffler", float(clampf(value, 0.0, 1.0)))

## Cold start. A cold start: the starter cranks and the engine catches to a fast, lumpy idle. Range 0-1 fraction. Default 0. Path engine.cold.
var engine_cold: float:
	get:
		return source.get_parameter("engine.cold")
	set(value):
		source.set_parameter("engine.cold", float(clampf(value, 0.0, 1.0)))

## Listener. Where you listen from: behind the exhaust, the engine bay, the cabin or trackside as the car passes. Options: Exhaust | Engine bay | Cabin | Pass-by. Default Exhaust. Path listener.view.
var listener_view: ListenerView:
	get:
		return roundi(source.get_parameter("listener.view")) as ListenerView
	set(value):
		source.set_parameter("listener.view", float(clampi(value, 0, 3)))

## Road and wind. Level of the tyre and wind noise in the mix. Range 0-1 fraction. Default 0. Path mix.road.
var mix_road: float:
	get:
		return source.get_parameter("mix.road")
	set(value):
		source.set_parameter("mix.road", float(clampf(value, 0.0, 1.0)))

## Headers. Length of the header pipes from each cylinder to the collector, which sets the lowest exhaust resonances. Range 0.3-1.2 m. Default 0.66 m. Path exhaust.header.
var exhaust_header: float:
	get:
		return source.get_parameter("exhaust.header")
	set(value):
		source.set_parameter("exhaust.header", float(clampf(value, 0.3, 1.2)))

## Muffler length. Length of the muffler body, which moves the resonances it adds and absorbs. Range 0.2-0.9 m. Default 0.9 m. Path exhaust.chamber.
var exhaust_chamber: float:
	get:
		return source.get_parameter("exhaust.chamber")
	set(value):
		source.set_parameter("exhaust.chamber", float(clampf(value, 0.2, 0.9)))

## Tailpipe. Length of the tailpipe after the muffler, which sets the last resonance before the sound radiates. Range 0.15-1.5 m. Default 1.5 m. Path exhaust.tail.
var exhaust_tail: float:
	get:
		return source.get_parameter("exhaust.tail")
	set(value):
		source.set_parameter("exhaust.tail", float(clampf(value, 0.15, 1.5)))

## Pipe bore. The pipe's diameter: a wide bore radiates lower and loses less to the walls; a narrow one sounds tighter and more damped. Range 35-90 mm. Default 90 mm. Path exhaust.bore.
var exhaust_bore: float:
	get:
		return source.get_parameter("exhaust.bore")
	set(value):
		source.set_parameter("exhaust.bore", float(clampf(value, 35.0, 90.0)))

## Space. The surroundings: open air, a city street, a concrete garage or a tunnel, with their echoes and tail. Options: Open | Street | Garage | Tunnel. Default Garage. Path listener.space.
var listener_space: ListenerSpace:
	get:
		return roundi(source.get_parameter("listener.space")) as ListenerSpace
	set(value):
		source.set_parameter("listener.space", float(clampi(value, 0, 3)))

## Space amount. How much of the echoes and reverb of the chosen space you hear. Range 0-1 fraction. Default 0.5. Path mix.space.
var mix_space: float:
	get:
		return source.get_parameter("mix.space")
	set(value):
		source.set_parameter("mix.space", float(clampf(value, 0.0, 1.0)))

## Brake. How hard the brake is pressed in Drive mode, slowing the car and dropping the revs. Range 0-1 fraction. Default 0. Path car.brake.
var car_brake: float:
	get:
		return source.get_parameter("car.brake")
	set(value):
		source.set_parameter("car.brake", float(clampf(value, 0.0, 1.0)))

## Gearbox. Automatic changes gear for you; Manual leaves gear changes to you. Options: Automatic | Manual. Default Automatic. Path drive.gearbox.
var drive_gearbox: DriveGearbox:
	get:
		return roundi(source.get_parameter("drive.gearbox")) as DriveGearbox
	set(value):
		source.set_parameter("drive.gearbox", float(clampi(value, 0, 1)))

## Detail. Full models the whole car. Far is a cheaper mono car for distant traffic: one exhaust bank, no cabin, valvetrain, whines or wind, and no echoes or reverb tail of its own. Options: Full | Far. Default Full. Path listener.detail.
var listener_detail: ListenerDetail:
	get:
		return roundi(source.get_parameter("listener.detail")) as ListenerDetail
	set(value):
		source.set_parameter("listener.detail", float(clampi(value, 0, 1)))
