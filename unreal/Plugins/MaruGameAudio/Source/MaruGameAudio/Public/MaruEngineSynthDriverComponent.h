#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MaruEngineSynthDriverComponent.generated.h"

class UMaruEngineSynthComponent;

/**
 * Gameplay telemetry for Engine Synth: put it beside a Maru Engine Synth
 * component and write your vehicle's RPM, throttle, gear, speed and brake.
 * Each tick it selects Game mode and sends the values, held inside the
 * module's ranges. The module owns the synthesis and smoothing; this
 * component only forwards controls.
 */
UCLASS(ClassGroup = (Audio), meta = (BlueprintSpawnableComponent, DisplayName = "Maru Engine Synth Driver"))
class MARUGAMEAUDIO_API UMaruEngineSynthDriverComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UMaruEngineSynthDriverComponent();

    /** Engine speed in rpm (600-9000). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio|Maru|Engine Synth|Telemetry", meta = (ClampMin = "600", ClampMax = "9000"))
    double Rpm = 900;

    /** Accelerator position, 0-1. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio|Maru|Engine Synth|Telemetry", meta = (ClampMin = "0", ClampMax = "1"))
    double Throttle = 0;

    /** Selected gear, 0 for neutral (0-6). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio|Maru|Engine Synth|Telemetry", meta = (ClampMin = "0", ClampMax = "6"))
    int32 Gear = 1;

    /** Road speed in km/h (0-300). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio|Maru|Engine Synth|Telemetry", meta = (ClampMin = "0", ClampMax = "300"))
    double SpeedKmh = 0;

    /** Brake pressure, 0-1. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio|Maru|Engine Synth|Telemetry", meta = (ClampMin = "0", ClampMax = "1"))
    double Brake = 0;

    /** Engine Synth source to drive; the owner's first one when unset. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio|Maru|Engine Synth")
    TObjectPtr<UMaruEngineSynthComponent> Source;

    /** Sets every telemetry value at once; the next tick sends them. */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Engine Synth|Telemetry")
    void SetTelemetry(double InRpm, double InThrottle, int32 InGear, double InSpeedKmh, double InBrake);

    /** False after the source refused a value (its status is not Accepted); see the output log. */
    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Engine Synth|Telemetry")
    bool IsDriving() const { return !bRefused; }

    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
    bool bRefused = false;
};
