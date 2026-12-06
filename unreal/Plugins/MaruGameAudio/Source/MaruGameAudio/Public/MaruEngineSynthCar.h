#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MaruEngineSynthComponent.h"
#include "MaruEngineSynthCar.generated.h"

class UCameraComponent;
class UStaticMeshComponent;

/**
 * Showroom car for the Engine Synth demo. The car stays parked: the module's
 * Drive mode owns RPM, speed and shifts from the pedals, and its Listener
 * control owns the perspective. This pawn only turns keys into pedal pressure
 * and moves the camera to match the chosen listening position.
 *
 * The car starts muted; M unmutes. W / Up gas, S / Down brake (brake wins),
 * 1-3 cars, C perspective, Space Auto lap, Q / E manual gears, R release.
 */
UCLASS(meta = (DisplayName = "Maru Engine Synth Showroom Car"))
class MARUGAMEAUDIO_API AMaruEngineSynthCar : public APawn
{
    GENERATED_BODY()

public:
    AMaruEngineSynthCar();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Maru|Engine Synth")
    TObjectPtr<UMaruEngineSynthComponent> Engine;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Maru|Engine Synth")
    TObjectPtr<UCameraComponent> Camera;

    /** Cars selected by keys 1, 2 and 3. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maru|Engine Synth")
    TArray<EMaruEngineSynthPreset> Cars = {
        EMaruEngineSynthPreset::Hatchback, EMaruEngineSynthPreset::V8, EMaruEngineSynthPreset::Rally };

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maru|Engine Synth")
    int32 SelectedCar = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maru|Engine Synth")
    EMaruEngineSynthListenerView View = EMaruEngineSynthListenerView::Exhaust;

    /** Seconds for a pedal to travel most of the way when pressed and released. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maru|Engine Synth|Pedals", meta = (ClampMin = "0.01"))
    float PressSeconds = 0.18f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maru|Engine Synth|Pedals", meta = (ClampMin = "0.01"))
    float ReleaseSeconds = 0.3f;

    /** Start silent so a launch never plays sound unasked; M unmutes. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maru|Engine Synth")
    bool bStartMuted = true;

    /** Bind the showroom keys when possessed. Off when your own input drives the car. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maru|Engine Synth")
    bool bShowroomKeys = true;

    UFUNCTION(BlueprintCallable, Category = "Maru|Engine Synth")
    void SelectCar(int32 Index);

    UFUNCTION(BlueprintCallable, Category = "Maru|Engine Synth")
    void SetView(EMaruEngineSynthListenerView NewView);

    UFUNCTION(BlueprintCallable, Category = "Maru|Engine Synth")
    void CycleView();

    UFUNCTION(BlueprintCallable, Category = "Maru|Engine Synth")
    void SetAutoLap(bool bEnabled);

    UFUNCTION(BlueprintCallable, Category = "Maru|Engine Synth|Pedals")
    void SetPedalsHeld(bool bGas, bool bBrake);

    UFUNCTION(BlueprintCallable, Category = "Maru|Engine Synth")
    void ShiftManual(int32 Delta);

    UFUNCTION(BlueprintCallable, Category = "Maru|Engine Synth")
    void ReleaseControls();

    UFUNCTION(BlueprintCallable, Category = "Maru|Engine Synth")
    void ToggleMute();

    UFUNCTION(BlueprintPure, Category = "Maru|Engine Synth|Pedals")
    float GetGas() const { return Gas; }

    UFUNCTION(BlueprintPure, Category = "Maru|Engine Synth|Pedals")
    float GetBrake() const { return Brake; }

    UFUNCTION(BlueprintPure, Category = "Maru|Engine Synth")
    bool IsAutoLap() const { return bAutoLap; }

    UFUNCTION(BlueprintPure, Category = "Maru|Engine Synth")
    bool IsMuted() const { return bMuted; }

    UFUNCTION(BlueprintPure, Category = "Maru|Engine Synth")
    int32 GetManualGear() const { return bManualGears ? ManualGear : -1; }

    /** One line per state, for the demo HUD. */
    UFUNCTION(BlueprintPure, Category = "Maru|Engine Synth")
    TArray<FString> DescribeState() const;

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;

private:
    void ApplySelection();
    void PlaceCamera();
    void AddPart(const TCHAR* Name, UStaticMesh* Mesh, const FVector& Location, const FVector& Scale, const FRotator& Rotation, const FLinearColor& Color);
    void GasPressed() { bGasHeld = true; }
    void GasReleased() { bGasHeld = false; }
    void BrakePressed() { bBrakeHeld = true; }
    void BrakeReleased() { bBrakeHeld = false; }

    UPROPERTY()
    TArray<TObjectPtr<UStaticMeshComponent>> Parts;
    TArray<FLinearColor> PartColors;

    bool bGasHeld = false;
    bool bBrakeHeld = false;
    bool bAutoLap = false;
    bool bMuted = false;
    bool bManualGears = false;
    int32 ManualGear = 1;
    float Gas = 0;
    float Brake = 0;
    float SentGas = -1;
    float SentBrake = -1;
    EMaruGameAudioResult LastResult = EMaruGameAudioResult::NotReady;
};
