#pragma once

#include "CoreMinimal.h"
#include "Components/SynthComponent.h"
#include "HAL/CriticalSection.h"
#include <memory>
#include "MaruGameAudioComponent.generated.h"

namespace maru_unreal_game { class RenderLease; }
struct MaruGame;

UENUM(BlueprintType)
enum class EMaruGameAudioResult : uint8
{
    Accepted,
    NotReady,
    WrongThread,
    InvalidValue,
    UnknownParameter,
    NativeCapacityOrInitializationFailure,
    IdentityMismatch,
    UnsupportedFormat,
    GeneratorBusy,
    InvalidBuffer,
    NativeProcessFailure,
    NoteQueueFull,
    MidiUnsupported
};

// An individual canonical instrument source. Bank semantics and Code Sequencer
// resources are deliberately not advertised by this component.
UCLASS(ClassGroup = (Audio), meta = (BlueprintSpawnableComponent))
class MARUGAMEAUDIO_API UMaruGameAudioComponent : public USynthComponent
{
    GENERATED_BODY()

public:
    UMaruGameAudioComponent(const FObjectInitializer& ObjectInitializer);
    virtual ~UMaruGameAudioComponent() override;

    UPROPERTY(EditAnywhere, Category = "Audio|Maru|Initial Parameters")
    TMap<FString, double> InitialParameters;

    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Module Parameters")
    EMaruGameAudioResult SetModuleParameter(const FString& ParameterPath, double PhysicalValue);

    /** Reads the last value set for a control (physical units, enum index). */
    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Module Parameters")
    EMaruGameAudioResult GetModuleParameter(const FString& ParameterPath, double& PhysicalValue) const;

    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Module Parameters")
    TArray<FString> GetModuleParameterPaths() const;

    UFUNCTION(BlueprintCallable, Category = "Audio|Maru|Notes")
    EMaruGameAudioResult ScheduleNote(int32 Note, double Velocity, int64 AbsoluteFrame, int32 DurationFrames);

    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Diagnostics")
    int64 GetRenderedFrame() const;

    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Diagnostics")
    int64 GetLateEventCount() const;

    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Diagnostics")
    int64 GetProcessFailureCount() const;

    UFUNCTION(BlueprintPure, Category = "Audio|Maru|Diagnostics")
    EMaruGameAudioResult GetSourceStatus() const;

    virtual void OnUnregister() override;
    virtual void BeginDestroy() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

protected:
    virtual bool Init(int32& SampleRate) override;
    virtual ISoundGeneratorPtr CreateSoundGenerator(const FSoundGeneratorInitParams& InParams) override;

    // Game thread, on a fresh native instance before InitialParameters and
    // before any generator exists. Generated module components apply presets.
    virtual EMaruGameAudioResult ConfigureNewInstance(MaruGame* Native) { return EMaruGameAudioResult::Accepted; }
    // Game thread only. Index is the canonical parameter index Init verified.
    EMaruGameAudioResult SetModuleParameterIndex(uint32 Index, double PhysicalValue);
    // NaN when not ready, off the game thread or out of range.
    double GetModuleParameterIndex(uint32 Index) const;
    // The ready native instance for control-thread calls, or null.
    MaruGame* GetReadyNativeInstance() const;

private:
    void RetireLease();
    std::shared_ptr<maru_unreal_game::RenderLease> CurrentLease() const;
    // Swaps in Next and returns the previous lease.
    std::shared_ptr<maru_unreal_game::RenderLease> PublishLease(std::shared_ptr<maru_unreal_game::RenderLease> Next);
    // Guards the pointer between game-thread controls and the engine's
    // CreateSoundGenerator call. The audio callback holds its own reference
    // and never takes this lock.
    mutable FCriticalSection LeaseLock;
    std::shared_ptr<maru_unreal_game::RenderLease> Lease;
    EMaruGameAudioResult InitializationResult = EMaruGameAudioResult::NotReady;
};
