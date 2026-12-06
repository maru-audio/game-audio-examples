// Generated from com.maruaudio.engine-synth module.json. Do not edit.
#pragma once

#include "CoreMinimal.h"
#include "MaruGameAudioComponent.h"
#include "MaruEngineSynthComponent.generated.h"

/** Mode: values of drive.mode. */
UENUM(BlueprintType)
enum class EMaruEngineSynthDriveMode : uint8
{
    Game = 0 UMETA(DisplayName = "Game"),
    Drive = 1 UMETA(DisplayName = "Drive"),
    AutoLap = 2 UMETA(DisplayName = "Auto lap"),
};

/** Layout: values of engine.layout. */
UENUM(BlueprintType)
enum class EMaruEngineSynthEngineLayout : uint8
{
    Inline = 0 UMETA(DisplayName = "Inline"),
    VCrossPlane = 1 UMETA(DisplayName = "V cross-plane"),
    VFlatPlane = 2 UMETA(DisplayName = "V flat-plane"),
    Boxer = 3 UMETA(DisplayName = "Boxer"),
};

/** Induction: values of engine.induction. */
UENUM(BlueprintType)
enum class EMaruEngineSynthEngineInduction : uint8
{
    Natural = 0 UMETA(DisplayName = "Natural"),
    Turbo = 1 UMETA(DisplayName = "Turbo"),
    Supercharger = 2 UMETA(DisplayName = "Supercharger"),
};

/** Listener: values of listener.view. */
UENUM(BlueprintType)
enum class EMaruEngineSynthListenerView : uint8
{
    Exhaust = 0 UMETA(DisplayName = "Exhaust"),
    EngineBay = 1 UMETA(DisplayName = "Engine bay"),
    Cabin = 2 UMETA(DisplayName = "Cabin"),
    PassBy = 3 UMETA(DisplayName = "Pass-by"),
};

/** Space: values of listener.space. */
UENUM(BlueprintType)
enum class EMaruEngineSynthListenerSpace : uint8
{
    Open = 0 UMETA(DisplayName = "Open"),
    Street = 1 UMETA(DisplayName = "Street"),
    Garage = 2 UMETA(DisplayName = "Garage"),
    Tunnel = 3 UMETA(DisplayName = "Tunnel"),
};

/** Gearbox: values of drive.gearbox. */
UENUM(BlueprintType)
enum class EMaruEngineSynthDriveGearbox : uint8
{
    Automatic = 0 UMETA(DisplayName = "Automatic"),
    Manual = 1 UMETA(DisplayName = "Manual"),
};

/** Detail: values of listener.detail. */
UENUM(BlueprintType)
enum class EMaruEngineSynthListenerDetail : uint8
{
    Full = 0 UMETA(DisplayName = "Full"),
    Far = 1 UMETA(DisplayName = "Far"),
};

/** Factory presets of Engine Synth, in module order. */
UENUM(BlueprintType)
enum class EMaruEngineSynthPreset : uint8
{
    GarageTurbo = 0 UMETA(DisplayName = "Garage turbo"),
    Hatchback = 1 UMETA(DisplayName = "Hot hatch"),
    V8 = 2 UMETA(DisplayName = "V8 muscle"),
    Twin = 3 UMETA(DisplayName = "Twin-cylinder bike"),
    Six = 4 UMETA(DisplayName = "Smooth straight six"),
    Idle = 5 UMETA(DisplayName = "Idle at the line"),
    Far = 6 UMETA(DisplayName = "Passing in the distance"),
    Rally = 7 UMETA(DisplayName = "Turbo boxer rally car"),
    Blower = 8 UMETA(DisplayName = "Supercharged V8"),
    Flatplane = 9 UMETA(DisplayName = "Flat-plane V8 supercar"),
    Cabin = 10 UMETA(DisplayName = "Hot hatch, driver's seat"),
    Bay = 11 UMETA(DisplayName = "Under the bonnet"),
    Trackside = 12 UMETA(DisplayName = "V8 trackside pass-by"),
    Tunnel = 13 UMETA(DisplayName = "Flat-plane V8 through a tunnel"),
    Street = 14 UMETA(DisplayName = "Hot hatch down a city street"),
    Cold = 15 UMETA(DisplayName = "Cold start"),
};

/**
 * Engine Synth as an Unreal audio source: every control
 * from the module's declaration, typed for Blueprint, plus its factory presets.
 */
UCLASS(ClassGroup = (Audio), meta = (BlueprintSpawnableComponent, DisplayName = "Maru Engine Synth"))
class MARUGAMEAUDIO_API UMaruEngineSynthComponent : public UMaruGameAudioComponent
{
    GENERATED_BODY()

public:
    UMaruEngineSynthComponent(const FObjectInitializer& ObjectInitializer);

    /** Apply InitialPreset to each new native instance before Initial Parameters. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio|Maru|Engine Synth|Presets")
    bool bApplyInitialPreset = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio|Maru|Engine Synth|Presets", meta = (EditCondition = "bApplyInitialPreset"))
    EMaruEngineSynthPreset InitialPreset = EMaruEngineSynthPreset::GarageTurbo;

    /** Sets every control the preset stores. Stops at the first refused value. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Presets")
    EMaruGameAudioResult ApplyPreset(EMaruEngineSynthPreset Preset);

    /** The canonical preset ID, for saving and analytics. */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Presets")
    static FString GetPresetId(EMaruEngineSynthPreset Preset);

    /** Mode Who drives: Game follows RPM, throttle, gear and speed sent from outside, Drive takes the pedals, Auto lap plays a repeatable lap. Canonical path: drive.mode. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Car")
    EMaruGameAudioResult SetDriveMode(EMaruEngineSynthDriveMode Value);

    /** Last value set for drive.mode (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Car")
    EMaruEngineSynthDriveMode GetDriveMode() const;

    /** RPM Engine speed in revolutions per minute: the pitch and pulse rate of the firing; driven by the car model outside Game mode. Range 600 to 9000 rpm; default 900. Canonical path: car.rpm. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Car")
    EMaruGameAudioResult SetCarRpm(double Value);

    /** Last value set for car.rpm (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Car")
    double GetCarRpm() const;

    /** Throttle How far the accelerator is pressed: more load, louder and harsher; lifting off brings pops and engine braking. Range 0 to 1; default 0. Canonical path: car.throttle. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Car")
    EMaruGameAudioResult SetCarThrottle(double Value);

    /** Last value set for car.throttle (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Car")
    double GetCarThrottle() const;

    /** Gear The selected gear, 0 for neutral; sets how road speed and engine speed relate. Range 0 to 6; default 1. Canonical path: car.gear. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Car")
    EMaruGameAudioResult SetCarGear(int32 Value);

    /** Last value set for car.gear (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Car")
    int32 GetCarGear() const;

    /** Cylinders How many cylinders fire per cycle, which sets the pulse rate and the character of the burble. Range 2 to 8; default 4. Canonical path: engine.cylinders. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Engine")
    EMaruGameAudioResult SetEngineCylinders(int32 Value);

    /** Last value set for engine.cylinders (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Engine")
    int32 GetEngineCylinders() const;

    /** Roughness Uneven firing and cylinder-to-cylinder variation, from smooth to lumpy. Range 0 to 1; default 0.37. Canonical path: engine.rough. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Engine")
    EMaruGameAudioResult SetEngineRough(double Value);

    /** Last value set for engine.rough (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Engine")
    double GetEngineRough() const;

    /** Exhaust pipe The mid-pipe length, from short to long, which moves where the exhaust resonances fall. Range 0 to 1; default 0.89. Canonical path: engine.pipe. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Engine")
    EMaruGameAudioResult SetEnginePipe(double Value);

    /** Last value set for engine.pipe (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Engine")
    double GetEnginePipe() const;

    /** Redline Where the automatic gearbox shifts and the engine stops revving higher. Range 4500 to 9000 rpm; default 8200. Canonical path: engine.redline. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Engine")
    EMaruGameAudioResult SetEngineRedline(double Value);

    /** Last value set for engine.redline (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Engine")
    double GetEngineRedline() const;

    /** Crackle How often unburnt fuel pops in the exhaust when you lift off the throttle (afterfire). Range 0 to 1; default 0.4. Canonical path: engine.crackle. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Engine")
    EMaruGameAudioResult SetEngineCrackle(double Value);

    /** Last value set for engine.crackle (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Engine")
    double GetEngineCrackle() const;

    /** Distance How far away you hear the car: quieter and darker further away. Range 0 to 1; default 0.44. Canonical path: listener.distance. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Listener")
    EMaruGameAudioResult SetListenerDistance(double Value);

    /** Last value set for listener.distance (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Listener")
    double GetListenerDistance() const;

    /** Exhaust Level of the exhaust in the mix. Range 0 to 1; default 1. Canonical path: mix.exhaust. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Mix")
    EMaruGameAudioResult SetMixExhaust(double Value);

    /** Last value set for mix.exhaust (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Mix")
    double GetMixExhaust() const;

    /** Intake Level of the intake roar and induction sounds in the mix. Range 0 to 1; default 0.45. Canonical path: mix.intake. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Mix")
    EMaruGameAudioResult SetMixIntake(double Value);

    /** Last value set for mix.intake (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Mix")
    double GetMixIntake() const;

    /** Mechanical Level of the valvetrain, block and gearbox noise in the mix. Range 0 to 1; default 0.62. Canonical path: mix.mechanical. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Mix")
    EMaruGameAudioResult SetMixMechanical(double Value);

    /** Last value set for mix.mechanical (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Mix")
    double GetMixMechanical() const;

    /** Level The overall output level. Range 0 to 1; default 0.7. Canonical path: master.level. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Output")
    EMaruGameAudioResult SetMasterLevel(double Value);

    /** Last value set for master.level (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Output")
    double GetMasterLevel() const;

    /** Speed Road speed in km/h, which drives tyre and wind noise and the pass-by Doppler shift. Range 0 to 300 km/h; default 0. Canonical path: car.speed. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Car")
    EMaruGameAudioResult SetCarSpeed(double Value);

    /** Last value set for car.speed (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Car")
    double GetCarSpeed() const;

    /** Layout Inline, cross-plane V (the V8 burble), flat-plane V (a high scream) or boxer (an unequal-header rumble). Canonical path: engine.layout. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Engine")
    EMaruGameAudioResult SetEngineLayout(EMaruEngineSynthEngineLayout Value);

    /** Last value set for engine.layout (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Engine")
    EMaruEngineSynthEngineLayout GetEngineLayout() const;

    /** Induction Natural aspiration, a turbo with lag, whistle and blow-off, or a whining supercharger. Canonical path: engine.induction. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Engine")
    EMaruGameAudioResult SetEngineInduction(EMaruEngineSynthEngineInduction Value);

    /** Last value set for engine.induction (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Engine")
    EMaruEngineSynthEngineInduction GetEngineInduction() const;

    /** Muffler From a straight, loud pipe to a quiet stock muffler. Range 0 to 1; default 0.91. Canonical path: engine.muffler. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Engine")
    EMaruGameAudioResult SetEngineMuffler(double Value);

    /** Last value set for engine.muffler (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Engine")
    double GetEngineMuffler() const;

    /** Cold start A cold start: the starter cranks and the engine catches to a fast, lumpy idle. Range 0 to 1; default 0. Canonical path: engine.cold. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Engine")
    EMaruGameAudioResult SetEngineCold(double Value);

    /** Last value set for engine.cold (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Engine")
    double GetEngineCold() const;

    /** Listener Where you listen from: behind the exhaust, the engine bay, the cabin or trackside as the car passes. Canonical path: listener.view. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Listener")
    EMaruGameAudioResult SetListenerView(EMaruEngineSynthListenerView Value);

    /** Last value set for listener.view (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Listener")
    EMaruEngineSynthListenerView GetListenerView() const;

    /** Road and wind Level of the tyre and wind noise in the mix. Range 0 to 1; default 0. Canonical path: mix.road. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Mix")
    EMaruGameAudioResult SetMixRoad(double Value);

    /** Last value set for mix.road (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Mix")
    double GetMixRoad() const;

    /** Headers Length of the header pipes from each cylinder to the collector, which sets the lowest exhaust resonances. Range 0.3 to 1.2 m; default 0.66. Canonical path: exhaust.header. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Exhaust")
    EMaruGameAudioResult SetExhaustHeader(double Value);

    /** Last value set for exhaust.header (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Exhaust")
    double GetExhaustHeader() const;

    /** Muffler length Length of the muffler body, which moves the resonances it adds and absorbs. Range 0.2 to 0.9 m; default 0.9. Canonical path: exhaust.chamber. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Exhaust")
    EMaruGameAudioResult SetExhaustChamber(double Value);

    /** Last value set for exhaust.chamber (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Exhaust")
    double GetExhaustChamber() const;

    /** Tailpipe Length of the tailpipe after the muffler, which sets the last resonance before the sound radiates. Range 0.15 to 1.5 m; default 1.5. Canonical path: exhaust.tail. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Exhaust")
    EMaruGameAudioResult SetExhaustTail(double Value);

    /** Last value set for exhaust.tail (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Exhaust")
    double GetExhaustTail() const;

    /** Pipe bore The pipe's diameter: a wide bore radiates lower and loses less to the walls; a narrow one sounds tighter and more damped. Range 35 to 90 mm; default 90. Canonical path: exhaust.bore. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Exhaust")
    EMaruGameAudioResult SetExhaustBore(double Value);

    /** Last value set for exhaust.bore (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Exhaust")
    double GetExhaustBore() const;

    /** Space The surroundings: open air, a city street, a concrete garage or a tunnel, with their echoes and tail. Canonical path: listener.space. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Listener")
    EMaruGameAudioResult SetListenerSpace(EMaruEngineSynthListenerSpace Value);

    /** Last value set for listener.space (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Listener")
    EMaruEngineSynthListenerSpace GetListenerSpace() const;

    /** Space amount How much of the echoes and reverb of the chosen space you hear. Range 0 to 1; default 0.5. Canonical path: mix.space. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Mix")
    EMaruGameAudioResult SetMixSpace(double Value);

    /** Last value set for mix.space (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Mix")
    double GetMixSpace() const;

    /** Brake How hard the brake is pressed in Drive mode, slowing the car and dropping the revs. Range 0 to 1; default 0. Canonical path: car.brake. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Car")
    EMaruGameAudioResult SetCarBrake(double Value);

    /** Last value set for car.brake (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Car")
    double GetCarBrake() const;

    /** Gearbox Automatic changes gear for you; Manual leaves gear changes to you. Canonical path: drive.gearbox. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Car")
    EMaruGameAudioResult SetDriveGearbox(EMaruEngineSynthDriveGearbox Value);

    /** Last value set for drive.gearbox (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Car")
    EMaruEngineSynthDriveGearbox GetDriveGearbox() const;

    /** Detail Full models the whole car. Far is a cheaper mono car for distant traffic: one exhaust bank, no cabin, valvetrain, whines or wind, and no echoes or reverb tail of its own. Canonical path: listener.detail. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Listener")
    EMaruGameAudioResult SetListenerDetail(EMaruEngineSynthListenerDetail Value);

    /** Last value set for listener.detail (the control, not a simulated result). */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Listener")
    EMaruEngineSynthListenerDetail GetListenerDetail() const;

protected:
    virtual EMaruGameAudioResult ConfigureNewInstance(MaruGame* Native) override;
};
