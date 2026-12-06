// Generated from com.maruaudio.engine-synth module metadata by the Maru game handoff. Do not edit.
// Engine Synth: typed controls over the Maru game C ABI.
#pragma once
#include "maru_game.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace maru::engine_synth
{
inline constexpr const char* ModuleId = "com.maruaudio.engine-synth";
inline constexpr uint32_t ParameterCount = 30;

/// Mode. Who drives: Game follows RPM, throttle, gear and speed sent from outside, Drive takes the pedals, Auto lap plays a repeatable lap. Options: Game | Drive | Auto lap. Default Drive. Path drive.mode.
enum class DriveMode : uint32_t { Game = 0, Drive = 1, AutoLap = 2 };
/// Layout. Inline, cross-plane V (the V8 burble), flat-plane V (a high scream) or boxer (an unequal-header rumble). Options: Inline | V cross-plane | V flat-plane | Boxer. Default V cross-plane. Path engine.layout.
enum class EngineLayout : uint32_t { Inline = 0, VCrossPlane = 1, VFlatPlane = 2, Boxer = 3 };
/// Induction. Natural aspiration, a turbo with lag, whistle and blow-off, or a whining supercharger. Options: Natural | Turbo | Supercharger. Default Turbo. Path engine.induction.
enum class EngineInduction : uint32_t { Natural = 0, Turbo = 1, Supercharger = 2 };
/// Listener. Where you listen from: behind the exhaust, the engine bay, the cabin or trackside as the car passes. Options: Exhaust | Engine bay | Cabin | Pass-by. Default Exhaust. Path listener.view.
enum class ListenerView : uint32_t { Exhaust = 0, EngineBay = 1, Cabin = 2, PassBy = 3 };
/// Space. The surroundings: open air, a city street, a concrete garage or a tunnel, with their echoes and tail. Options: Open | Street | Garage | Tunnel. Default Garage. Path listener.space.
enum class ListenerSpace : uint32_t { Open = 0, Street = 1, Garage = 2, Tunnel = 3 };
/// Gearbox. Automatic changes gear for you; Manual leaves gear changes to you. Options: Automatic | Manual. Default Automatic. Path drive.gearbox.
enum class DriveGearbox : uint32_t { Automatic = 0, Manual = 1 };
/// Detail. Full models the whole car. Far is a cheaper mono car for distant traffic: one exhaust bank, no cabin, valvetrain, whines or wind, and no echoes or reverb tail of its own. Options: Full | Far. Default Full. Path listener.detail.
enum class ListenerDetail : uint32_t { Full = 0, Far = 1 };

/// Canonical parameter indices in the native library.
struct Index
{
    static constexpr uint32_t DriveMode = 0;
    static constexpr uint32_t CarRpm = 1;
    static constexpr uint32_t CarThrottle = 2;
    static constexpr uint32_t CarGear = 3;
    static constexpr uint32_t EngineCylinders = 4;
    static constexpr uint32_t EngineRough = 5;
    static constexpr uint32_t EnginePipe = 6;
    static constexpr uint32_t EngineRedline = 7;
    static constexpr uint32_t EngineCrackle = 8;
    static constexpr uint32_t ListenerDistance = 9;
    static constexpr uint32_t MixExhaust = 10;
    static constexpr uint32_t MixIntake = 11;
    static constexpr uint32_t MixMechanical = 12;
    static constexpr uint32_t MasterLevel = 13;
    static constexpr uint32_t CarSpeed = 14;
    static constexpr uint32_t EngineLayout = 15;
    static constexpr uint32_t EngineInduction = 16;
    static constexpr uint32_t EngineMuffler = 17;
    static constexpr uint32_t EngineCold = 18;
    static constexpr uint32_t ListenerView = 19;
    static constexpr uint32_t MixRoad = 20;
    static constexpr uint32_t ExhaustHeader = 21;
    static constexpr uint32_t ExhaustChamber = 22;
    static constexpr uint32_t ExhaustTail = 23;
    static constexpr uint32_t ExhaustBore = 24;
    static constexpr uint32_t ListenerSpace = 25;
    static constexpr uint32_t MixSpace = 26;
    static constexpr uint32_t CarBrake = 27;
    static constexpr uint32_t DriveGearbox = 28;
    static constexpr uint32_t ListenerDetail = 29;
};

/// Stable parameter paths.
struct Path
{
    static constexpr const char* DriveMode = "drive.mode";
    static constexpr const char* CarRpm = "car.rpm";
    static constexpr const char* CarThrottle = "car.throttle";
    static constexpr const char* CarGear = "car.gear";
    static constexpr const char* EngineCylinders = "engine.cylinders";
    static constexpr const char* EngineRough = "engine.rough";
    static constexpr const char* EnginePipe = "engine.pipe";
    static constexpr const char* EngineRedline = "engine.redline";
    static constexpr const char* EngineCrackle = "engine.crackle";
    static constexpr const char* ListenerDistance = "listener.distance";
    static constexpr const char* MixExhaust = "mix.exhaust";
    static constexpr const char* MixIntake = "mix.intake";
    static constexpr const char* MixMechanical = "mix.mechanical";
    static constexpr const char* MasterLevel = "master.level";
    static constexpr const char* CarSpeed = "car.speed";
    static constexpr const char* EngineLayout = "engine.layout";
    static constexpr const char* EngineInduction = "engine.induction";
    static constexpr const char* EngineMuffler = "engine.muffler";
    static constexpr const char* EngineCold = "engine.cold";
    static constexpr const char* ListenerView = "listener.view";
    static constexpr const char* MixRoad = "mix.road";
    static constexpr const char* ExhaustHeader = "exhaust.header";
    static constexpr const char* ExhaustChamber = "exhaust.chamber";
    static constexpr const char* ExhaustTail = "exhaust.tail";
    static constexpr const char* ExhaustBore = "exhaust.bore";
    static constexpr const char* ListenerSpace = "listener.space";
    static constexpr const char* MixSpace = "mix.space";
    static constexpr const char* CarBrake = "car.brake";
    static constexpr const char* DriveGearbox = "drive.gearbox";
    static constexpr const char* ListenerDetail = "listener.detail";
};

/// True when module `Module` of the linked library has exactly these parameters.
inline bool Matches(uint32_t Module)
{
    static constexpr const char* Paths[ParameterCount] = {
        Path::DriveMode,
        Path::CarRpm,
        Path::CarThrottle,
        Path::CarGear,
        Path::EngineCylinders,
        Path::EngineRough,
        Path::EnginePipe,
        Path::EngineRedline,
        Path::EngineCrackle,
        Path::ListenerDistance,
        Path::MixExhaust,
        Path::MixIntake,
        Path::MixMechanical,
        Path::MasterLevel,
        Path::CarSpeed,
        Path::EngineLayout,
        Path::EngineInduction,
        Path::EngineMuffler,
        Path::EngineCold,
        Path::ListenerView,
        Path::MixRoad,
        Path::ExhaustHeader,
        Path::ExhaustChamber,
        Path::ExhaustTail,
        Path::ExhaustBore,
        Path::ListenerSpace,
        Path::MixSpace,
        Path::CarBrake,
        Path::DriveGearbox,
        Path::ListenerDetail,
    };
    if (maru_game_module_parameter_count(Module) != ParameterCount) return false;
    for (uint32_t I = 0; I < ParameterCount; ++I)
        if (maru_game_module_parameter_index(Module, Paths[I]) != static_cast<int32_t>(I)) return false;
    return true;
}

/// Creates an instance on the control thread, or nullptr when the library
/// lacks this module or its parameters differ from this header.
inline MaruGame* Create(double SampleRate)
{
    const int32_t Module = maru_game_find_module(ModuleId);
    if (Module < 0 || !Matches(static_cast<uint32_t>(Module))) return nullptr;
    return maru_game_module_create(static_cast<uint32_t>(Module), SampleRate);
}

/// Typed setters/getters for one native instance (control thread only).
class Controls
{
public:
    explicit Controls(MaruGame* InInstance = nullptr) : Instance(InInstance) {}
    MaruGame* GetInstance() const { return Instance; }

    /// Mode. Who drives: Game follows RPM, throttle, gear and speed sent from outside, Drive takes the pedals, Auto lap plays a repeatable lap. Options: Game | Drive | Auto lap. Default Drive. Path drive.mode.
    bool SetDriveMode(DriveMode Value) { return Write(Index::DriveMode, Path::DriveMode, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 2u))); }
    /// RPM. Engine speed in revolutions per minute: the pitch and pulse rate of the firing; driven by the car model outside Game mode. Range 600-9000 rpm. Default 900 rpm. Path car.rpm.
    bool SetCarRpm(double Value) { return Write(Index::CarRpm, Path::CarRpm, std::clamp(Value, 600.0, 9000.0)); }
    /// Throttle. How far the accelerator is pressed: more load, louder and harsher; lifting off brings pops and engine braking. Range 0-1 fraction. Default 0. Path car.throttle.
    bool SetCarThrottle(double Value) { return Write(Index::CarThrottle, Path::CarThrottle, std::clamp(Value, 0.0, 1.0)); }
    /// Gear. The selected gear, 0 for neutral; sets how road speed and engine speed relate. Range 0-6. Default 1. Path car.gear.
    bool SetCarGear(int32_t Value) { return Write(Index::CarGear, Path::CarGear, static_cast<double>(std::clamp<int32_t>(Value, 0, 6))); }
    /// Cylinders. How many cylinders fire per cycle, which sets the pulse rate and the character of the burble. Range 2-8. Default 4. Path engine.cylinders.
    bool SetEngineCylinders(int32_t Value) { return Write(Index::EngineCylinders, Path::EngineCylinders, static_cast<double>(std::clamp<int32_t>(Value, 2, 8))); }
    /// Roughness. Uneven firing and cylinder-to-cylinder variation, from smooth to lumpy. Range 0-1 fraction. Default 0.37. Path engine.rough.
    bool SetEngineRough(double Value) { return Write(Index::EngineRough, Path::EngineRough, std::clamp(Value, 0.0, 1.0)); }
    /// Exhaust pipe. The mid-pipe length, from short to long, which moves where the exhaust resonances fall. Range 0-1 fraction. Default 0.89. Path engine.pipe.
    bool SetEnginePipe(double Value) { return Write(Index::EnginePipe, Path::EnginePipe, std::clamp(Value, 0.0, 1.0)); }
    /// Redline. Where the automatic gearbox shifts and the engine stops revving higher. Range 4500-9000 rpm. Default 8200 rpm. Path engine.redline.
    bool SetEngineRedline(double Value) { return Write(Index::EngineRedline, Path::EngineRedline, std::clamp(Value, 4500.0, 9000.0)); }
    /// Crackle. How often unburnt fuel pops in the exhaust when you lift off the throttle (afterfire). Range 0-1 fraction. Default 0.4. Path engine.crackle.
    bool SetEngineCrackle(double Value) { return Write(Index::EngineCrackle, Path::EngineCrackle, std::clamp(Value, 0.0, 1.0)); }
    /// Distance. How far away you hear the car: quieter and darker further away. Range 0-1 fraction. Default 0.44. Path listener.distance.
    bool SetListenerDistance(double Value) { return Write(Index::ListenerDistance, Path::ListenerDistance, std::clamp(Value, 0.0, 1.0)); }
    /// Exhaust. Level of the exhaust in the mix. Range 0-1 fraction. Default 1. Path mix.exhaust.
    bool SetMixExhaust(double Value) { return Write(Index::MixExhaust, Path::MixExhaust, std::clamp(Value, 0.0, 1.0)); }
    /// Intake. Level of the intake roar and induction sounds in the mix. Range 0-1 fraction. Default 0.45. Path mix.intake.
    bool SetMixIntake(double Value) { return Write(Index::MixIntake, Path::MixIntake, std::clamp(Value, 0.0, 1.0)); }
    /// Mechanical. Level of the valvetrain, block and gearbox noise in the mix. Range 0-1 fraction. Default 0.62. Path mix.mechanical.
    bool SetMixMechanical(double Value) { return Write(Index::MixMechanical, Path::MixMechanical, std::clamp(Value, 0.0, 1.0)); }
    /// Level. The overall output level. Range 0-1 fraction. Default 0.7. Path master.level.
    bool SetMasterLevel(double Value) { return Write(Index::MasterLevel, Path::MasterLevel, std::clamp(Value, 0.0, 1.0)); }
    /// Speed. Road speed in km/h, which drives tyre and wind noise and the pass-by Doppler shift. Range 0-300 km/h. Default 0 km/h. Path car.speed.
    bool SetCarSpeed(double Value) { return Write(Index::CarSpeed, Path::CarSpeed, std::clamp(Value, 0.0, 300.0)); }
    /// Layout. Inline, cross-plane V (the V8 burble), flat-plane V (a high scream) or boxer (an unequal-header rumble). Options: Inline | V cross-plane | V flat-plane | Boxer. Default V cross-plane. Path engine.layout.
    bool SetEngineLayout(EngineLayout Value) { return Write(Index::EngineLayout, Path::EngineLayout, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 3u))); }
    /// Induction. Natural aspiration, a turbo with lag, whistle and blow-off, or a whining supercharger. Options: Natural | Turbo | Supercharger. Default Turbo. Path engine.induction.
    bool SetEngineInduction(EngineInduction Value) { return Write(Index::EngineInduction, Path::EngineInduction, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 2u))); }
    /// Muffler. From a straight, loud pipe to a quiet stock muffler. Range 0-1 fraction. Default 0.91. Path engine.muffler.
    bool SetEngineMuffler(double Value) { return Write(Index::EngineMuffler, Path::EngineMuffler, std::clamp(Value, 0.0, 1.0)); }
    /// Cold start. A cold start: the starter cranks and the engine catches to a fast, lumpy idle. Range 0-1 fraction. Default 0. Path engine.cold.
    bool SetEngineCold(double Value) { return Write(Index::EngineCold, Path::EngineCold, std::clamp(Value, 0.0, 1.0)); }
    /// Listener. Where you listen from: behind the exhaust, the engine bay, the cabin or trackside as the car passes. Options: Exhaust | Engine bay | Cabin | Pass-by. Default Exhaust. Path listener.view.
    bool SetListenerView(ListenerView Value) { return Write(Index::ListenerView, Path::ListenerView, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 3u))); }
    /// Road and wind. Level of the tyre and wind noise in the mix. Range 0-1 fraction. Default 0. Path mix.road.
    bool SetMixRoad(double Value) { return Write(Index::MixRoad, Path::MixRoad, std::clamp(Value, 0.0, 1.0)); }
    /// Headers. Length of the header pipes from each cylinder to the collector, which sets the lowest exhaust resonances. Range 0.3-1.2 m. Default 0.66 m. Path exhaust.header.
    bool SetExhaustHeader(double Value) { return Write(Index::ExhaustHeader, Path::ExhaustHeader, std::clamp(Value, 0.3, 1.2)); }
    /// Muffler length. Length of the muffler body, which moves the resonances it adds and absorbs. Range 0.2-0.9 m. Default 0.9 m. Path exhaust.chamber.
    bool SetExhaustChamber(double Value) { return Write(Index::ExhaustChamber, Path::ExhaustChamber, std::clamp(Value, 0.2, 0.9)); }
    /// Tailpipe. Length of the tailpipe after the muffler, which sets the last resonance before the sound radiates. Range 0.15-1.5 m. Default 1.5 m. Path exhaust.tail.
    bool SetExhaustTail(double Value) { return Write(Index::ExhaustTail, Path::ExhaustTail, std::clamp(Value, 0.15, 1.5)); }
    /// Pipe bore. The pipe's diameter: a wide bore radiates lower and loses less to the walls; a narrow one sounds tighter and more damped. Range 35-90 mm. Default 90 mm. Path exhaust.bore.
    bool SetExhaustBore(double Value) { return Write(Index::ExhaustBore, Path::ExhaustBore, std::clamp(Value, 35.0, 90.0)); }
    /// Space. The surroundings: open air, a city street, a concrete garage or a tunnel, with their echoes and tail. Options: Open | Street | Garage | Tunnel. Default Garage. Path listener.space.
    bool SetListenerSpace(ListenerSpace Value) { return Write(Index::ListenerSpace, Path::ListenerSpace, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 3u))); }
    /// Space amount. How much of the echoes and reverb of the chosen space you hear. Range 0-1 fraction. Default 0.5. Path mix.space.
    bool SetMixSpace(double Value) { return Write(Index::MixSpace, Path::MixSpace, std::clamp(Value, 0.0, 1.0)); }
    /// Brake. How hard the brake is pressed in Drive mode, slowing the car and dropping the revs. Range 0-1 fraction. Default 0. Path car.brake.
    bool SetCarBrake(double Value) { return Write(Index::CarBrake, Path::CarBrake, std::clamp(Value, 0.0, 1.0)); }
    /// Gearbox. Automatic changes gear for you; Manual leaves gear changes to you. Options: Automatic | Manual. Default Automatic. Path drive.gearbox.
    bool SetDriveGearbox(DriveGearbox Value) { return Write(Index::DriveGearbox, Path::DriveGearbox, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 1u))); }
    /// Detail. Full models the whole car. Far is a cheaper mono car for distant traffic: one exhaust bank, no cabin, valvetrain, whines or wind, and no echoes or reverb tail of its own. Options: Full | Far. Default Full. Path listener.detail.
    bool SetListenerDetail(ListenerDetail Value) { return Write(Index::ListenerDetail, Path::ListenerDetail, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 1u))); }

    DriveMode GetDriveMode() const { return static_cast<DriveMode>(static_cast<uint32_t>(std::lround(Read(Index::DriveMode)))); }
    double GetCarRpm() const { return Read(Index::CarRpm); }
    double GetCarThrottle() const { return Read(Index::CarThrottle); }
    int32_t GetCarGear() const { return static_cast<int32_t>(std::lround(Read(Index::CarGear))); }
    int32_t GetEngineCylinders() const { return static_cast<int32_t>(std::lround(Read(Index::EngineCylinders))); }
    double GetEngineRough() const { return Read(Index::EngineRough); }
    double GetEnginePipe() const { return Read(Index::EnginePipe); }
    double GetEngineRedline() const { return Read(Index::EngineRedline); }
    double GetEngineCrackle() const { return Read(Index::EngineCrackle); }
    double GetListenerDistance() const { return Read(Index::ListenerDistance); }
    double GetMixExhaust() const { return Read(Index::MixExhaust); }
    double GetMixIntake() const { return Read(Index::MixIntake); }
    double GetMixMechanical() const { return Read(Index::MixMechanical); }
    double GetMasterLevel() const { return Read(Index::MasterLevel); }
    double GetCarSpeed() const { return Read(Index::CarSpeed); }
    EngineLayout GetEngineLayout() const { return static_cast<EngineLayout>(static_cast<uint32_t>(std::lround(Read(Index::EngineLayout)))); }
    EngineInduction GetEngineInduction() const { return static_cast<EngineInduction>(static_cast<uint32_t>(std::lround(Read(Index::EngineInduction)))); }
    double GetEngineMuffler() const { return Read(Index::EngineMuffler); }
    double GetEngineCold() const { return Read(Index::EngineCold); }
    ListenerView GetListenerView() const { return static_cast<ListenerView>(static_cast<uint32_t>(std::lround(Read(Index::ListenerView)))); }
    double GetMixRoad() const { return Read(Index::MixRoad); }
    double GetExhaustHeader() const { return Read(Index::ExhaustHeader); }
    double GetExhaustChamber() const { return Read(Index::ExhaustChamber); }
    double GetExhaustTail() const { return Read(Index::ExhaustTail); }
    double GetExhaustBore() const { return Read(Index::ExhaustBore); }
    ListenerSpace GetListenerSpace() const { return static_cast<ListenerSpace>(static_cast<uint32_t>(std::lround(Read(Index::ListenerSpace)))); }
    double GetMixSpace() const { return Read(Index::MixSpace); }
    double GetCarBrake() const { return Read(Index::CarBrake); }
    DriveGearbox GetDriveGearbox() const { return static_cast<DriveGearbox>(static_cast<uint32_t>(std::lround(Read(Index::DriveGearbox)))); }
    ListenerDetail GetListenerDetail() const { return static_cast<ListenerDetail>(static_cast<uint32_t>(std::lround(Read(Index::ListenerDetail)))); }

private:
    bool Write(uint32_t Parameter, const char*, double Value) { return Instance && maru_game_set(Instance, Parameter, Value) != 0; }
    double Read(uint32_t Parameter) const { return Instance ? maru_game_get(Instance, Parameter) : NAN; }
    MaruGame* Instance;
};

/// Typed setters for a component that takes `SetModuleParameter(path, value)`
/// and reports an enum result with an `Accepted` value (Unreal's
/// UMaruGameAudioComponent). Before the component starts, put setup values
/// in its InitialParameters with the Path constants instead.
template <class TComponent>
class ComponentControls
{
public:
    explicit ComponentControls(TComponent* InComponent = nullptr) : Component(InComponent) {}
    TComponent* GetComponent() const { return Component; }

    /// Mode. Who drives: Game follows RPM, throttle, gear and speed sent from outside, Drive takes the pedals, Auto lap plays a repeatable lap. Options: Game | Drive | Auto lap. Default Drive. Path drive.mode.
    bool SetDriveMode(DriveMode Value) { return Write(Index::DriveMode, Path::DriveMode, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 2u))); }
    /// RPM. Engine speed in revolutions per minute: the pitch and pulse rate of the firing; driven by the car model outside Game mode. Range 600-9000 rpm. Default 900 rpm. Path car.rpm.
    bool SetCarRpm(double Value) { return Write(Index::CarRpm, Path::CarRpm, std::clamp(Value, 600.0, 9000.0)); }
    /// Throttle. How far the accelerator is pressed: more load, louder and harsher; lifting off brings pops and engine braking. Range 0-1 fraction. Default 0. Path car.throttle.
    bool SetCarThrottle(double Value) { return Write(Index::CarThrottle, Path::CarThrottle, std::clamp(Value, 0.0, 1.0)); }
    /// Gear. The selected gear, 0 for neutral; sets how road speed and engine speed relate. Range 0-6. Default 1. Path car.gear.
    bool SetCarGear(int32_t Value) { return Write(Index::CarGear, Path::CarGear, static_cast<double>(std::clamp<int32_t>(Value, 0, 6))); }
    /// Cylinders. How many cylinders fire per cycle, which sets the pulse rate and the character of the burble. Range 2-8. Default 4. Path engine.cylinders.
    bool SetEngineCylinders(int32_t Value) { return Write(Index::EngineCylinders, Path::EngineCylinders, static_cast<double>(std::clamp<int32_t>(Value, 2, 8))); }
    /// Roughness. Uneven firing and cylinder-to-cylinder variation, from smooth to lumpy. Range 0-1 fraction. Default 0.37. Path engine.rough.
    bool SetEngineRough(double Value) { return Write(Index::EngineRough, Path::EngineRough, std::clamp(Value, 0.0, 1.0)); }
    /// Exhaust pipe. The mid-pipe length, from short to long, which moves where the exhaust resonances fall. Range 0-1 fraction. Default 0.89. Path engine.pipe.
    bool SetEnginePipe(double Value) { return Write(Index::EnginePipe, Path::EnginePipe, std::clamp(Value, 0.0, 1.0)); }
    /// Redline. Where the automatic gearbox shifts and the engine stops revving higher. Range 4500-9000 rpm. Default 8200 rpm. Path engine.redline.
    bool SetEngineRedline(double Value) { return Write(Index::EngineRedline, Path::EngineRedline, std::clamp(Value, 4500.0, 9000.0)); }
    /// Crackle. How often unburnt fuel pops in the exhaust when you lift off the throttle (afterfire). Range 0-1 fraction. Default 0.4. Path engine.crackle.
    bool SetEngineCrackle(double Value) { return Write(Index::EngineCrackle, Path::EngineCrackle, std::clamp(Value, 0.0, 1.0)); }
    /// Distance. How far away you hear the car: quieter and darker further away. Range 0-1 fraction. Default 0.44. Path listener.distance.
    bool SetListenerDistance(double Value) { return Write(Index::ListenerDistance, Path::ListenerDistance, std::clamp(Value, 0.0, 1.0)); }
    /// Exhaust. Level of the exhaust in the mix. Range 0-1 fraction. Default 1. Path mix.exhaust.
    bool SetMixExhaust(double Value) { return Write(Index::MixExhaust, Path::MixExhaust, std::clamp(Value, 0.0, 1.0)); }
    /// Intake. Level of the intake roar and induction sounds in the mix. Range 0-1 fraction. Default 0.45. Path mix.intake.
    bool SetMixIntake(double Value) { return Write(Index::MixIntake, Path::MixIntake, std::clamp(Value, 0.0, 1.0)); }
    /// Mechanical. Level of the valvetrain, block and gearbox noise in the mix. Range 0-1 fraction. Default 0.62. Path mix.mechanical.
    bool SetMixMechanical(double Value) { return Write(Index::MixMechanical, Path::MixMechanical, std::clamp(Value, 0.0, 1.0)); }
    /// Level. The overall output level. Range 0-1 fraction. Default 0.7. Path master.level.
    bool SetMasterLevel(double Value) { return Write(Index::MasterLevel, Path::MasterLevel, std::clamp(Value, 0.0, 1.0)); }
    /// Speed. Road speed in km/h, which drives tyre and wind noise and the pass-by Doppler shift. Range 0-300 km/h. Default 0 km/h. Path car.speed.
    bool SetCarSpeed(double Value) { return Write(Index::CarSpeed, Path::CarSpeed, std::clamp(Value, 0.0, 300.0)); }
    /// Layout. Inline, cross-plane V (the V8 burble), flat-plane V (a high scream) or boxer (an unequal-header rumble). Options: Inline | V cross-plane | V flat-plane | Boxer. Default V cross-plane. Path engine.layout.
    bool SetEngineLayout(EngineLayout Value) { return Write(Index::EngineLayout, Path::EngineLayout, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 3u))); }
    /// Induction. Natural aspiration, a turbo with lag, whistle and blow-off, or a whining supercharger. Options: Natural | Turbo | Supercharger. Default Turbo. Path engine.induction.
    bool SetEngineInduction(EngineInduction Value) { return Write(Index::EngineInduction, Path::EngineInduction, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 2u))); }
    /// Muffler. From a straight, loud pipe to a quiet stock muffler. Range 0-1 fraction. Default 0.91. Path engine.muffler.
    bool SetEngineMuffler(double Value) { return Write(Index::EngineMuffler, Path::EngineMuffler, std::clamp(Value, 0.0, 1.0)); }
    /// Cold start. A cold start: the starter cranks and the engine catches to a fast, lumpy idle. Range 0-1 fraction. Default 0. Path engine.cold.
    bool SetEngineCold(double Value) { return Write(Index::EngineCold, Path::EngineCold, std::clamp(Value, 0.0, 1.0)); }
    /// Listener. Where you listen from: behind the exhaust, the engine bay, the cabin or trackside as the car passes. Options: Exhaust | Engine bay | Cabin | Pass-by. Default Exhaust. Path listener.view.
    bool SetListenerView(ListenerView Value) { return Write(Index::ListenerView, Path::ListenerView, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 3u))); }
    /// Road and wind. Level of the tyre and wind noise in the mix. Range 0-1 fraction. Default 0. Path mix.road.
    bool SetMixRoad(double Value) { return Write(Index::MixRoad, Path::MixRoad, std::clamp(Value, 0.0, 1.0)); }
    /// Headers. Length of the header pipes from each cylinder to the collector, which sets the lowest exhaust resonances. Range 0.3-1.2 m. Default 0.66 m. Path exhaust.header.
    bool SetExhaustHeader(double Value) { return Write(Index::ExhaustHeader, Path::ExhaustHeader, std::clamp(Value, 0.3, 1.2)); }
    /// Muffler length. Length of the muffler body, which moves the resonances it adds and absorbs. Range 0.2-0.9 m. Default 0.9 m. Path exhaust.chamber.
    bool SetExhaustChamber(double Value) { return Write(Index::ExhaustChamber, Path::ExhaustChamber, std::clamp(Value, 0.2, 0.9)); }
    /// Tailpipe. Length of the tailpipe after the muffler, which sets the last resonance before the sound radiates. Range 0.15-1.5 m. Default 1.5 m. Path exhaust.tail.
    bool SetExhaustTail(double Value) { return Write(Index::ExhaustTail, Path::ExhaustTail, std::clamp(Value, 0.15, 1.5)); }
    /// Pipe bore. The pipe's diameter: a wide bore radiates lower and loses less to the walls; a narrow one sounds tighter and more damped. Range 35-90 mm. Default 90 mm. Path exhaust.bore.
    bool SetExhaustBore(double Value) { return Write(Index::ExhaustBore, Path::ExhaustBore, std::clamp(Value, 35.0, 90.0)); }
    /// Space. The surroundings: open air, a city street, a concrete garage or a tunnel, with their echoes and tail. Options: Open | Street | Garage | Tunnel. Default Garage. Path listener.space.
    bool SetListenerSpace(ListenerSpace Value) { return Write(Index::ListenerSpace, Path::ListenerSpace, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 3u))); }
    /// Space amount. How much of the echoes and reverb of the chosen space you hear. Range 0-1 fraction. Default 0.5. Path mix.space.
    bool SetMixSpace(double Value) { return Write(Index::MixSpace, Path::MixSpace, std::clamp(Value, 0.0, 1.0)); }
    /// Brake. How hard the brake is pressed in Drive mode, slowing the car and dropping the revs. Range 0-1 fraction. Default 0. Path car.brake.
    bool SetCarBrake(double Value) { return Write(Index::CarBrake, Path::CarBrake, std::clamp(Value, 0.0, 1.0)); }
    /// Gearbox. Automatic changes gear for you; Manual leaves gear changes to you. Options: Automatic | Manual. Default Automatic. Path drive.gearbox.
    bool SetDriveGearbox(DriveGearbox Value) { return Write(Index::DriveGearbox, Path::DriveGearbox, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 1u))); }
    /// Detail. Full models the whole car. Far is a cheaper mono car for distant traffic: one exhaust bank, no cabin, valvetrain, whines or wind, and no echoes or reverb tail of its own. Options: Full | Far. Default Full. Path listener.detail.
    bool SetListenerDetail(ListenerDetail Value) { return Write(Index::ListenerDetail, Path::ListenerDetail, static_cast<double>(std::min<uint32_t>(static_cast<uint32_t>(Value), 1u))); }

private:
    bool Write(uint32_t, const char* Parameter, double Value)
    {
        if (!Component) return false;
        const auto Result = Component->SetModuleParameter(Parameter, Value);
        return Result == decltype(Result)::Accepted;
    }
    TComponent* Component;
};
} // namespace maru::engine_synth
