extends Node2D
## Engine Synth showroom: the Maru GDExtension plays the canonical Processor.
## This script only sends pedal pressure, car presets and the listening view;
## the module's own car model owns RPM, speed, gears and pass-by sound.
## The drawn car and road are illustration, not measured vehicle state.

const CARS := ["hatchback", "v8", "rally"]
const VIEWS := ["Exhaust", "Engine bay", "Cabin", "Pass-by"]
const PRESS_RATE := 2.5   # pedal travel per second while held
const RELEASE_RATE := 4.0

@onready var maru: MaruGameSource = $Engine/Maru

var gas := 0.0
var brake := 0.0
var gas_held := false
var brake_held := false
var car := 0
var view := 0
var muted := true  # starts silent; M unmutes
var road := 0.0
var road_speed := 0.0
var _label: Label

func _ready() -> void:
	_label = Label.new()
	_label.position = Vector2(24, 20)
	add_child(_label)
	select_car(0)
	set_muted(true)  # before start: the scene never makes sound on launch
	maru.start()

## Gameplay API, also used by the headless check.
func select_car(index: int) -> void:
	car = clampi(index, 0, CARS.size() - 1)
	maru.apply_preset(CARS[car])
	maru.set_parameter("drive.mode", 1)  # Drive: the module takes the pedals
	set_view(view)

func set_view(index: int) -> void:
	view = posmod(index, VIEWS.size())
	maru.set_parameter("listener.view", view)

func next_view() -> void:
	set_view(view + 1)

func set_gas_held(held: bool) -> void:
	gas_held = held

func set_brake_held(held: bool) -> void:
	brake_held = held

func set_muted(value: bool) -> void:
	muted = value
	# Linear 0 is exact silence at the player; the engine keeps running.
	$Engine.volume_linear = 0.0 if muted else 1.0

func _unhandled_key_input(event: InputEvent) -> void:
	var key := event as InputEventKey
	if key == null or key.echo:
		return
	match key.physical_keycode:
		KEY_W, KEY_UP: set_gas_held(key.pressed)
		KEY_S, KEY_DOWN: set_brake_held(key.pressed)
		KEY_C: if key.pressed: next_view()
		KEY_M: if key.pressed: set_muted(not muted)
		KEY_1, KEY_KP_1: if key.pressed: select_car(0)
		KEY_2, KEY_KP_2: if key.pressed: select_car(1)
		KEY_3, KEY_KP_3: if key.pressed: select_car(2)

func _process(delta: float) -> void:
	# Braking overrides gas, as in the module's Drive mode.
	var want_gas := gas_held and not brake_held
	gas = move_toward(gas, 1.0 if want_gas else 0.0, (PRESS_RATE if want_gas else RELEASE_RATE) * delta)
	brake = move_toward(brake, 1.0 if brake_held else 0.0, (PRESS_RATE if brake_held else RELEASE_RATE) * delta)
	maru.set_parameter("car.throttle", gas)
	maru.set_parameter("car.brake", brake)
	road_speed = clampf(road_speed + (gas * 300.0 - brake * 600.0 - 40.0) * delta, 0.0, 900.0)
	road = fmod(road + road_speed * delta, 80.0)
	_label.text = "%s — view: %s\n%s\nW/Up gas %3d%%   S/Down brake %3d%%\n1–3 car   C view   M mute" % [
		CARS[car], VIEWS[view], "MUTED — press M to unmute" if muted else "Sound on — M mutes",
		roundi(gas * 100), roundi(brake * 100)]
	queue_redraw()

func _draw() -> void:
	var size := get_viewport_rect().size
	var ground := size.y * 0.72
	draw_rect(Rect2(0, ground, size.x, size.y - ground), Color(0.16, 0.17, 0.19))
	for i in range(-1, int(size.x / 80.0) + 2):
		draw_rect(Rect2(i * 80.0 - road, ground + 40, 40, 6), Color(0.85, 0.85, 0.8))
	var bob := sin(Time.get_ticks_msec() * 0.03) * gas * 2.0
	var x := size.x * 0.5 - 140
	var y := ground - 70 + bob
	var paint: Color = [Color(0.85, 0.2, 0.15), Color(0.15, 0.25, 0.7), Color(0.9, 0.75, 0.1)][car]
	draw_rect(Rect2(x, y + 20, 280, 40), paint)
	draw_colored_polygon(PackedVector2Array([Vector2(x + 60, y + 20), Vector2(x + 100, y - 10),
		Vector2(x + 190, y - 10), Vector2(x + 230, y + 20)]), paint.darkened(0.2))
	for wx in [x + 60, x + 220]:
		draw_circle(Vector2(wx, ground - 10), 22, Color(0.05, 0.05, 0.05))
		draw_circle(Vector2(wx, ground - 10), 9, Color(0.6, 0.6, 0.6))
	var marker: Vector2 = [Vector2(x - 10, y + 50), Vector2(x + 250, y + 25), Vector2(x + 150, y + 5), Vector2(x + 140, ground + 80)][view]
	draw_circle(marker, 7, Color(0.3, 0.9, 0.6))
