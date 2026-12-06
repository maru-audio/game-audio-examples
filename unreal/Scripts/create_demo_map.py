"""Create /Game/Maru/EngineSynthDemo with the Editor's own asset APIs.

Run headless: UnrealEditor-Cmd <project> -run=pythonscript -script=<this file>
The map holds presentation only (floor, light, sky) and one showroom car; the
plugin's Engine Synth component owns every sound.
"""
import unreal

MAP = "/Game/Maru/EngineSynthDemo"
levels = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

if unreal.EditorAssetLibrary.does_asset_exist(MAP):
    unreal.log("Maru demo map exists; leaving it unchanged: " + MAP)
else:
    if not levels.new_level(MAP):
        raise RuntimeError("Could not create " + MAP)

    def spawn(cls, location, rotation=unreal.Rotator(0, 0, 0)):
        actor = actors.spawn_actor_from_class(cls, location, rotation)
        if actor is None:
            raise RuntimeError("Could not spawn " + str(cls))
        return actor

    floor = spawn(unreal.StaticMeshActor, unreal.Vector(0, 0, 0))
    floor.static_mesh_component.set_static_mesh(unreal.load_asset("/Engine/BasicShapes/Plane.Plane"))
    floor.set_actor_scale3d(unreal.Vector(400, 400, 1))
    floor.set_actor_label("Showroom floor")

    sun = spawn(unreal.DirectionalLight, unreal.Vector(0, 0, 800), unreal.Rotator(0, -40, -35))
    sun.set_actor_label("Sun")
    sun.light_component.set_editor_property("atmosphere_sun_light", True)
    sky = spawn(unreal.SkyLight, unreal.Vector(0, 0, 400))
    sky.light_component.set_editor_property("real_time_capture", True)
    sky.set_actor_label("Sky light")
    spawn(unreal.SkyAtmosphere, unreal.Vector(0, 0, 0)).set_actor_label("Sky")

    car_class = unreal.load_class(None, "/Script/MaruGameAudio.MaruEngineSynthCar")
    if car_class is None:
        raise RuntimeError("MaruGameAudio plugin is not loaded; build the project first")
    car = spawn(car_class, unreal.Vector(0, 0, 0))
    car.set_actor_label("Engine Synth car")

    game_mode = unreal.load_class(None, "/Script/MaruGameAudio.MaruEngineSynthDemoGameMode")
    world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
    world.get_world_settings().set_editor_property("default_game_mode", game_mode)

    if not levels.save_current_level():
        raise RuntimeError("Could not save " + MAP)
    unreal.log("Created Maru demo map " + MAP)
