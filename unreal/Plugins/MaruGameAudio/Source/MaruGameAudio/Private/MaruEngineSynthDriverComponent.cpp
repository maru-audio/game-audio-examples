#include "MaruEngineSynthDriverComponent.h"
#include "MaruEngineSynthComponent.h"
#include "MaruEngineSynthBinding.h"
#include "GameFramework/Actor.h"

namespace
{
// Telemetry outside the declared range (a stalled engine, a reversing car) is
// held at the module's limit rather than refused mid-drive.
double Limit(MaruEngineSynthBinding::Parameter Index, double Value)
{
    const auto& Info = MaruEngineSynthBinding::Parameters[Index];
    return FMath::IsFinite(Value) ? FMath::Clamp(Value, Info.Min, Info.Max) : Info.Default;
}
}

UMaruEngineSynthDriverComponent::UMaruEngineSynthDriverComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickGroup = TG_PostPhysics; // After vehicle movement.
}

void UMaruEngineSynthDriverComponent::SetTelemetry(double InRpm, double InThrottle, int32 InGear, double InSpeedKmh, double InBrake)
{
    Rpm = InRpm;
    Throttle = InThrottle;
    Gear = InGear;
    SpeedKmh = InSpeedKmh;
    Brake = InBrake;
}

void UMaruEngineSynthDriverComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    if (bRefused) return;
    if (!Source && GetOwner()) Source = GetOwner()->FindComponentByClass<UMaruEngineSynthComponent>();
    if (!Source || Source->GetSourceStatus() != EMaruGameAudioResult::Accepted) return;
    // Reapplied every tick so a restarted source (device change) resumes Game mode.
    const EMaruGameAudioResult Results[] = {
        Source->SetDriveMode(EMaruEngineSynthDriveMode::Game),
        Source->SetCarRpm(Limit(MaruEngineSynthBinding::CarRpm, Rpm)),
        Source->SetCarThrottle(Limit(MaruEngineSynthBinding::CarThrottle, Throttle)),
        Source->SetCarGear(static_cast<int32>(Limit(MaruEngineSynthBinding::CarGear, Gear))),
        Source->SetCarSpeed(Limit(MaruEngineSynthBinding::CarSpeed, FMath::Abs(SpeedKmh))),
        Source->SetCarBrake(Limit(MaruEngineSynthBinding::CarBrake, Brake)),
    };
    for (const EMaruGameAudioResult Result : Results)
    {
        if (Result == EMaruGameAudioResult::Accepted) continue;
        bRefused = true;
        UE_LOG(LogTemp, Error, TEXT("Maru Engine Synth refused telemetry (%s); values must stay inside the module's ranges."),
            *UEnum::GetValueAsString(Result));
        return;
    }
}
