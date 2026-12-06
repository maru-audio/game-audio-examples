#include "MaruGameAudioComponent.h"
#include "MaruGameRenderLease.hpp"
#include "MaruGameIdentity.h"
#include "Sound/SoundGenerator.h"
#include "Misc/ScopeLock.h"
#include <cstring>
#include <limits>

namespace
{
using maru_unreal_game::RenderLease;

class FMaruGameSoundGenerator final : public ISoundGenerator
{
public:
    explicit FMaruGameSoundGenerator(std::shared_ptr<RenderLease> InLease)
        : Lease(std::move(InLease)) {}
    virtual ~FMaruGameSoundGenerator() override { Lease->releaseGenerator(); }
    virtual int32 GetNumChannels() const override { return 2; }
    virtual int32 OnGenerateAudio(float* OutAudio, int32 NumSamples) override
    {
        return Lease->render(OutAudio, NumSamples);
    }
    virtual bool IsFinished() const override { return !Lease->ready(); }
private:
    const std::shared_ptr<RenderLease> Lease;
};

int64 BlueprintCounter(uint64_t Value)
{
    return static_cast<int64>(std::min<uint64_t>(Value, std::numeric_limits<int64>::max()));
}
}

UMaruGameAudioComponent::UMaruGameAudioComponent(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    NumChannels = 2;
    bAutoActivate = false;
    bAllowSpatialization = false; // The first admitted module already emits stereo.
}
UMaruGameAudioComponent::~UMaruGameAudioComponent() = default;

bool UMaruGameAudioComponent::Init(int32& SampleRate)
{
    if (!IsInGameThread()) return false;
    RetireLease();
    if (SampleRate <= 0)
    {
        InitializationResult = EMaruGameAudioResult::UnsupportedFormat;
        return false;
    }
    if (maru_game_abi_version() != 1 ||
        std::strcmp(maru_game_module_id(), MARU_UNREAL_GAME_MODULE_ID) != 0 ||
        maru_game_parameter_count() != MARU_UNREAL_GAME_PARAMETER_COUNT)
    {
        InitializationResult = EMaruGameAudioResult::IdentityMismatch;
        return false;
    }
    for (uint32_t Index = 0; Index < MARU_UNREAL_GAME_PARAMETER_COUNT; ++Index)
    {
        const char* Path = maru_game_parameter_path(Index);
        if (!Path || std::strcmp(Path, MaruUnrealGameParameterPaths[Index]) != 0)
        {
            InitializationResult = EMaruGameAudioResult::IdentityMismatch;
            return false;
        }
    }
    auto Next = maru_unreal_game::retirementPool().create(SampleRate);
    if (!Next)
    {
        InitializationResult = EMaruGameAudioResult::NativeCapacityOrInitializationFailure;
        return false;
    }
    const EMaruGameAudioResult Configured = ConfigureNewInstance(Next->native);
    if (Configured != EMaruGameAudioResult::Accepted)
    {
        Next->close();
        InitializationResult = Configured;
        return false;
    }
    for (const auto& Initial : InitialParameters)
    {
        const int32 Index = maru_game_parameter_index(TCHAR_TO_UTF8(*Initial.Key));
        if (Index < 0 || !FMath::IsFinite(Initial.Value) ||
            !maru_game_set(Next->native, static_cast<uint32_t>(Index), Initial.Value))
        {
            Next->close();
            InitializationResult = Index < 0 ? EMaruGameAudioResult::UnknownParameter
                : EMaruGameAudioResult::InvalidValue;
            return false;
        }
    }
    PublishLease(std::move(Next));
    InitializationResult = EMaruGameAudioResult::Accepted;
    return true;
}

ISoundGeneratorPtr UMaruGameAudioComponent::CreateSoundGenerator(const FSoundGeneratorInitParams& InParams)
{
    // The engine controls this method's thread (the audio thread). Do not read
    // editable properties or create native DSP here; Init published a prepared
    // lease. The lease lock guards only this pointer copy, never rendering.
    auto Current = CurrentLease();
    if (!Current || !Current->claimGenerator(InParams.SampleRate, InParams.NumChannels))
        return nullptr;
    return MakeShared<FMaruGameSoundGenerator, ESPMode::ThreadSafe>(std::move(Current));
}

EMaruGameAudioResult UMaruGameAudioComponent::SetModuleParameter(const FString& ParameterPath, double Value)
{
    if (!IsInGameThread()) return EMaruGameAudioResult::WrongThread;
    auto Current = CurrentLease();
    if (!Current || !Current->ready()) return EMaruGameAudioResult::NotReady;
    const int32 Index = maru_game_parameter_index(TCHAR_TO_UTF8(*ParameterPath));
    if (Index < 0) return EMaruGameAudioResult::UnknownParameter;
    if (!FMath::IsFinite(Value) || !maru_game_set(Current->native, static_cast<uint32_t>(Index), Value))
        return EMaruGameAudioResult::InvalidValue;
    return EMaruGameAudioResult::Accepted;
}

EMaruGameAudioResult UMaruGameAudioComponent::SetModuleParameterIndex(uint32 Index, double Value)
{
    if (!IsInGameThread()) return EMaruGameAudioResult::WrongThread;
    MaruGame* Native = GetReadyNativeInstance();
    if (!Native) return EMaruGameAudioResult::NotReady;
    if (Index >= MARU_UNREAL_GAME_PARAMETER_COUNT) return EMaruGameAudioResult::UnknownParameter;
    if (!FMath::IsFinite(Value) || !maru_game_set(Native, Index, Value))
        return EMaruGameAudioResult::InvalidValue;
    return EMaruGameAudioResult::Accepted;
}

double UMaruGameAudioComponent::GetModuleParameterIndex(uint32 Index) const
{
    MaruGame* Native = GetReadyNativeInstance();
    if (!Native || Index >= MARU_UNREAL_GAME_PARAMETER_COUNT)
        return std::numeric_limits<double>::quiet_NaN();
    return maru_game_get(Native, Index);
}

MaruGame* UMaruGameAudioComponent::GetReadyNativeInstance() const
{
    if (!IsInGameThread()) return nullptr;
    auto Current = CurrentLease();
    return Current && Current->ready() ? Current->native : nullptr;
}

EMaruGameAudioResult UMaruGameAudioComponent::GetModuleParameter(const FString& ParameterPath, double& Value) const
{
    Value = 0;
    if (!IsInGameThread()) return EMaruGameAudioResult::WrongThread;
    if (!GetReadyNativeInstance()) return EMaruGameAudioResult::NotReady;
    const int32 Index = maru_game_parameter_index(TCHAR_TO_UTF8(*ParameterPath));
    if (Index < 0) return EMaruGameAudioResult::UnknownParameter;
    Value = GetModuleParameterIndex(static_cast<uint32>(Index));
    return FMath::IsFinite(Value) ? EMaruGameAudioResult::Accepted : EMaruGameAudioResult::InvalidValue;
}

TArray<FString> UMaruGameAudioComponent::GetModuleParameterPaths() const
{
    TArray<FString> Result;
    if (!IsInGameThread()) return Result;
    Result.Reserve(MARU_UNREAL_GAME_PARAMETER_COUNT);
    for (const char* Path : MaruUnrealGameParameterPaths)
        Result.Add(UTF8_TO_TCHAR(Path));
    return Result;
}

EMaruGameAudioResult UMaruGameAudioComponent::ScheduleNote(int32 Note, double Velocity, int64 Frame, int32 Duration)
{
    if (!IsInGameThread()) return EMaruGameAudioResult::WrongThread;
    auto Current = CurrentLease();
    if (!Current || !Current->ready()) return EMaruGameAudioResult::NotReady;
    if (!MARU_UNREAL_GAME_MIDI_INPUT) return EMaruGameAudioResult::MidiUnsupported;
    if (Note < 0 || Note > 127 || !FMath::IsFinite(Velocity) || Velocity <= 0 ||
        Velocity > 1 || Frame < 0 || Duration <= 0)
        return EMaruGameAudioResult::InvalidValue;
    if (!maru_game_note(Current->native, static_cast<uint32_t>(Note), Velocity,
        static_cast<uint64_t>(Frame), static_cast<uint32_t>(Duration)))
        return EMaruGameAudioResult::NoteQueueFull;
    return EMaruGameAudioResult::Accepted;
}

int64 UMaruGameAudioComponent::GetRenderedFrame() const
{
    if (!IsInGameThread()) return 0;
    auto Current = CurrentLease();
    return Current ? BlueprintCounter(maru_game_frame(Current->native)) : 0;
}
int64 UMaruGameAudioComponent::GetLateEventCount() const
{
    if (!IsInGameThread()) return 0;
    auto Current = CurrentLease();
    return Current ? BlueprintCounter(maru_game_late_events(Current->native)) : 0;
}
int64 UMaruGameAudioComponent::GetProcessFailureCount() const
{
    if (!IsInGameThread()) return 0;
    auto Current = CurrentLease();
    return Current ? static_cast<int64>(Current->failures.load()) : 0;
}
EMaruGameAudioResult UMaruGameAudioComponent::GetSourceStatus() const
{
    if (!IsInGameThread()) return EMaruGameAudioResult::WrongThread;
    auto Current = CurrentLease();
    if (!Current) return InitializationResult;
    if (!Current->ready()) return EMaruGameAudioResult::NotReady;
    switch (Current->error.load())
    {
        case maru_unreal_game::Error::InvalidBuffer: return EMaruGameAudioResult::InvalidBuffer;
        case maru_unreal_game::Error::UnsupportedFormat: return EMaruGameAudioResult::UnsupportedFormat;
        case maru_unreal_game::Error::GeneratorBusy: return EMaruGameAudioResult::GeneratorBusy;
        case maru_unreal_game::Error::NativeProcessFailed: return EMaruGameAudioResult::NativeProcessFailure;
        case maru_unreal_game::Error::NotReady: return EMaruGameAudioResult::NotReady;
        case maru_unreal_game::Error::None: return EMaruGameAudioResult::Accepted;
    }
    return EMaruGameAudioResult::NotReady;
}

std::shared_ptr<RenderLease> UMaruGameAudioComponent::CurrentLease() const
{
    FScopeLock Guard(&LeaseLock);
    return Lease;
}

std::shared_ptr<RenderLease> UMaruGameAudioComponent::PublishLease(std::shared_ptr<RenderLease> Next)
{
    FScopeLock Guard(&LeaseLock);
    std::swap(Lease, Next);
    return Next;
}

void UMaruGameAudioComponent::RetireLease()
{
    auto Current = PublishLease({});
    if (Current) Current->close();
    InitializationResult = EMaruGameAudioResult::NotReady;
}
void UMaruGameAudioComponent::OnUnregister()
{
    RetireLease();
    Super::OnUnregister();
}
void UMaruGameAudioComponent::BeginDestroy()
{
    RetireLease();
    Super::BeginDestroy();
}
void UMaruGameAudioComponent::EndPlay(const EEndPlayReason::Type Reason)
{
    RetireLease();
    Super::EndPlay(Reason);
}
