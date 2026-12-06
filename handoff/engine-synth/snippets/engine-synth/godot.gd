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
