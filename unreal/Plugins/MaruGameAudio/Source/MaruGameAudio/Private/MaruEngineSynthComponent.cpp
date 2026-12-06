// Generated from com.maruaudio.engine-synth module.json. Do not edit.
#include "MaruEngineSynthComponent.h"
#include "MaruEngineSynthBinding.h"
#include "MaruGameIdentity.h"

static_assert(MaruEngineSynthBinding::ParameterCount == MARU_UNREAL_GAME_PARAMETER_COUNT,
    "Generated binding and native identity disagree; re-export the plugin.");

UMaruEngineSynthComponent::UMaruEngineSynthComponent(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
}

EMaruGameAudioResult UMaruEngineSynthComponent::ConfigureNewInstance(MaruGame* Native)
{
    if (!bApplyInitialPreset) return EMaruGameAudioResult::Accepted;
    return MaruEngineSynthBinding::ApplyPreset(Native, static_cast<uint32_t>(InitialPreset))
        ? EMaruGameAudioResult::Accepted : EMaruGameAudioResult::InvalidValue;
}

EMaruGameAudioResult UMaruEngineSynthComponent::ApplyPreset(EMaruEngineSynthPreset Preset)
{
    if (!IsInGameThread()) return EMaruGameAudioResult::WrongThread;
    MaruGame* Native = GetReadyNativeInstance();
    if (!Native) return EMaruGameAudioResult::NotReady;
    return MaruEngineSynthBinding::ApplyPreset(Native, static_cast<uint32_t>(Preset))
        ? EMaruGameAudioResult::Accepted : EMaruGameAudioResult::InvalidValue;
}

FString UMaruEngineSynthComponent::GetPresetId(EMaruEngineSynthPreset Preset)
{
    const uint32_t Index = static_cast<uint32_t>(Preset);
    return Index < MaruEngineSynthBinding::PresetCount ? FString(UTF8_TO_TCHAR(MaruEngineSynthBinding::Presets[Index].Id)) : FString();
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetDriveMode(EMaruEngineSynthDriveMode Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::DriveMode, static_cast<double>(static_cast<uint8>(Value)));
}

EMaruEngineSynthDriveMode UMaruEngineSynthComponent::GetDriveMode() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::DriveMode);
    const int32 Option = FMath::IsFinite(Value) ? FMath::RoundToInt32(Value) : 0;
    return static_cast<EMaruEngineSynthDriveMode>(FMath::Clamp(Option, 0, 2));
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetCarRpm(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::CarRpm, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetCarRpm() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::CarRpm);
    return FMath::IsFinite(Value) ? Value : 900.0;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetCarThrottle(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::CarThrottle, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetCarThrottle() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::CarThrottle);
    return FMath::IsFinite(Value) ? Value : 0.0;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetCarGear(int32 Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::CarGear, static_cast<double>(Value));
}

int32 UMaruEngineSynthComponent::GetCarGear() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::CarGear);
    return FMath::IsFinite(Value) ? FMath::RoundToInt32(Value) : 1;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetEngineCylinders(int32 Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::EngineCylinders, static_cast<double>(Value));
}

int32 UMaruEngineSynthComponent::GetEngineCylinders() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::EngineCylinders);
    return FMath::IsFinite(Value) ? FMath::RoundToInt32(Value) : 4;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetEngineRough(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::EngineRough, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetEngineRough() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::EngineRough);
    return FMath::IsFinite(Value) ? Value : 0.37;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetEnginePipe(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::EnginePipe, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetEnginePipe() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::EnginePipe);
    return FMath::IsFinite(Value) ? Value : 0.89;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetEngineRedline(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::EngineRedline, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetEngineRedline() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::EngineRedline);
    return FMath::IsFinite(Value) ? Value : 8200.0;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetEngineCrackle(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::EngineCrackle, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetEngineCrackle() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::EngineCrackle);
    return FMath::IsFinite(Value) ? Value : 0.4;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetListenerDistance(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::ListenerDistance, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetListenerDistance() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::ListenerDistance);
    return FMath::IsFinite(Value) ? Value : 0.44;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetMixExhaust(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::MixExhaust, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetMixExhaust() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::MixExhaust);
    return FMath::IsFinite(Value) ? Value : 1.0;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetMixIntake(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::MixIntake, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetMixIntake() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::MixIntake);
    return FMath::IsFinite(Value) ? Value : 0.45;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetMixMechanical(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::MixMechanical, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetMixMechanical() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::MixMechanical);
    return FMath::IsFinite(Value) ? Value : 0.62;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetMasterLevel(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::MasterLevel, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetMasterLevel() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::MasterLevel);
    return FMath::IsFinite(Value) ? Value : 0.7;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetCarSpeed(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::CarSpeed, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetCarSpeed() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::CarSpeed);
    return FMath::IsFinite(Value) ? Value : 0.0;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetEngineLayout(EMaruEngineSynthEngineLayout Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::EngineLayout, static_cast<double>(static_cast<uint8>(Value)));
}

EMaruEngineSynthEngineLayout UMaruEngineSynthComponent::GetEngineLayout() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::EngineLayout);
    const int32 Option = FMath::IsFinite(Value) ? FMath::RoundToInt32(Value) : 0;
    return static_cast<EMaruEngineSynthEngineLayout>(FMath::Clamp(Option, 0, 3));
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetEngineInduction(EMaruEngineSynthEngineInduction Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::EngineInduction, static_cast<double>(static_cast<uint8>(Value)));
}

EMaruEngineSynthEngineInduction UMaruEngineSynthComponent::GetEngineInduction() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::EngineInduction);
    const int32 Option = FMath::IsFinite(Value) ? FMath::RoundToInt32(Value) : 0;
    return static_cast<EMaruEngineSynthEngineInduction>(FMath::Clamp(Option, 0, 2));
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetEngineMuffler(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::EngineMuffler, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetEngineMuffler() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::EngineMuffler);
    return FMath::IsFinite(Value) ? Value : 0.91;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetEngineCold(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::EngineCold, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetEngineCold() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::EngineCold);
    return FMath::IsFinite(Value) ? Value : 0.0;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetListenerView(EMaruEngineSynthListenerView Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::ListenerView, static_cast<double>(static_cast<uint8>(Value)));
}

EMaruEngineSynthListenerView UMaruEngineSynthComponent::GetListenerView() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::ListenerView);
    const int32 Option = FMath::IsFinite(Value) ? FMath::RoundToInt32(Value) : 0;
    return static_cast<EMaruEngineSynthListenerView>(FMath::Clamp(Option, 0, 3));
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetMixRoad(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::MixRoad, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetMixRoad() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::MixRoad);
    return FMath::IsFinite(Value) ? Value : 0.0;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetExhaustHeader(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::ExhaustHeader, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetExhaustHeader() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::ExhaustHeader);
    return FMath::IsFinite(Value) ? Value : 0.66;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetExhaustChamber(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::ExhaustChamber, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetExhaustChamber() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::ExhaustChamber);
    return FMath::IsFinite(Value) ? Value : 0.9;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetExhaustTail(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::ExhaustTail, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetExhaustTail() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::ExhaustTail);
    return FMath::IsFinite(Value) ? Value : 1.5;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetExhaustBore(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::ExhaustBore, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetExhaustBore() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::ExhaustBore);
    return FMath::IsFinite(Value) ? Value : 90.0;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetListenerSpace(EMaruEngineSynthListenerSpace Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::ListenerSpace, static_cast<double>(static_cast<uint8>(Value)));
}

EMaruEngineSynthListenerSpace UMaruEngineSynthComponent::GetListenerSpace() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::ListenerSpace);
    const int32 Option = FMath::IsFinite(Value) ? FMath::RoundToInt32(Value) : 0;
    return static_cast<EMaruEngineSynthListenerSpace>(FMath::Clamp(Option, 0, 3));
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetMixSpace(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::MixSpace, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetMixSpace() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::MixSpace);
    return FMath::IsFinite(Value) ? Value : 0.5;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetCarBrake(double Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::CarBrake, static_cast<double>(Value));
}

double UMaruEngineSynthComponent::GetCarBrake() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::CarBrake);
    return FMath::IsFinite(Value) ? Value : 0.0;
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetDriveGearbox(EMaruEngineSynthDriveGearbox Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::DriveGearbox, static_cast<double>(static_cast<uint8>(Value)));
}

EMaruEngineSynthDriveGearbox UMaruEngineSynthComponent::GetDriveGearbox() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::DriveGearbox);
    const int32 Option = FMath::IsFinite(Value) ? FMath::RoundToInt32(Value) : 0;
    return static_cast<EMaruEngineSynthDriveGearbox>(FMath::Clamp(Option, 0, 1));
}

EMaruGameAudioResult UMaruEngineSynthComponent::SetListenerDetail(EMaruEngineSynthListenerDetail Value)
{
    return SetModuleParameterIndex(MaruEngineSynthBinding::ListenerDetail, static_cast<double>(static_cast<uint8>(Value)));
}

EMaruEngineSynthListenerDetail UMaruEngineSynthComponent::GetListenerDetail() const
{
    const double Value = GetModuleParameterIndex(MaruEngineSynthBinding::ListenerDetail);
    const int32 Option = FMath::IsFinite(Value) ? FMath::RoundToInt32(Value) : 0;
    return static_cast<EMaruEngineSynthListenerDetail>(FMath::Clamp(Option, 0, 1));
}
