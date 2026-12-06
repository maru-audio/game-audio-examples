#include "MaruEngineSynthRenderCommandlet.h"
#include "AudioDevice.h"
#include "AudioDeviceManager.h"
#include "AudioMixerDevice.h"
#include "AudioMixerPlatformNonRealtime.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "MaruEngineSynthCar.h"
#include "Misc/App.h"
#include "Misc/EngineVersion.h"
#include "Misc/Parse.h"
#include "Sound/SoundSubmix.h"
#include "Dom/JsonObject.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "UObject/Package.h"

DEFINE_LOG_CATEGORY_STATIC(LogMaruEngineSynthRender, Log, All);

namespace
{
constexpr int32 Rate = 48000;
// Unreal-sized callbacks in frames; deliberately different from the native test.
constexpr int32 CallbackFrames[] = {1024, 512, 333, 2048, 256, 480, 127};

using FControl = TFunction<EMaruGameAudioResult(UMaruEngineSynthRenderProbe&)>;
struct FStage { double Seconds; TArray<FControl> Controls; };

struct FRun
{
    TArray<float> Audio;
    int32 Refusals = 0;
    bool bGenerated = false;
};

struct FChecks
{
    TArray<FString> Failures;
    void Expect(bool bCondition, const FString& What)
    {
        if (!bCondition) Failures.Add(What);
        UE_LOG(LogMaruEngineSynthRender, Display, TEXT("%s %s"), bCondition ? TEXT("PASS") : TEXT("FAIL"), *What);
    }
};

UMaruEngineSynthRenderProbe* NewProbe()
{
    return NewObject<UMaruEngineSynthRenderProbe>(GetTransientPackage(), NAME_None, RF_Transient);
}

FSoundGeneratorInitParams GeneratorParams()
{
    FSoundGeneratorInitParams Params;
    Params.SampleRate = Rate;
    Params.NumChannels = 2;
    Params.NumFramesPerCallback = 1024;
    return Params;
}

FRun Render(TFunction<EMaruGameAudioResult(UMaruEngineSynthRenderProbe&)> Setup, const TArray<FStage>& Stages)
{
    FRun Run;
    UMaruEngineSynthRenderProbe* Probe = NewProbe();
    Probe->AddToRoot();
    int32 SampleRate = Rate;
    if (!Probe->ProbeInit(SampleRate)) { Probe->RemoveFromRoot(); return Run; }
    ISoundGeneratorPtr Generator = Probe->ProbeGenerator(GeneratorParams());
    if (!Generator.IsValid()) { Probe->RemoveFromRoot(); return Run; }
    Run.bGenerated = true;
    if (Setup && Setup(*Probe) != EMaruGameAudioResult::Accepted) ++Run.Refusals;
    int32 Block = 0;
    for (const FStage& Stage : Stages)
    {
        for (const FControl& Control : Stage.Controls)
            if (Control(*Probe) != EMaruGameAudioResult::Accepted) ++Run.Refusals;
        int32 Remaining = FMath::RoundToInt32(Stage.Seconds * Rate);
        while (Remaining > 0)
        {
            const int32 Frames = FMath::Min(CallbackFrames[Block++ % UE_ARRAY_COUNT(CallbackFrames)], Remaining);
            const int32 At = Run.Audio.AddUninitialized(Frames * 2);
            const int32 Written = Generator->OnGenerateAudio(Run.Audio.GetData() + At, Frames * 2);
            if (Written != Frames * 2) ++Run.Refusals;
            Remaining -= Frames;
        }
    }
    Generator.Reset();
    Probe->RemoveFromRoot();
    Probe->MarkAsGarbage();
    return Run;
}

double Rms(const TArray<float>& Audio, double From, double To)
{
    const int32 A = int32(From * Rate) * 2, B = FMath::Min(int32(To * Rate) * 2, Audio.Num());
    double Sum = 0;
    for (int32 I = A; I < B; ++I) Sum += double(Audio[I]) * Audio[I];
    return B > A ? FMath::Sqrt(Sum / double(B - A)) : 0;
}

double DifferenceRms(const TArray<float>& X, const TArray<float>& Y, double From, double To)
{
    const int32 A = int32(From * Rate) * 2, B = FMath::Min3(int32(To * Rate) * 2, X.Num(), Y.Num());
    double Sum = 0;
    for (int32 I = A; I < B; ++I) Sum += FMath::Square(double(X[I]) - Y[I]);
    return B > A ? FMath::Sqrt(Sum / double(B - A)) : 0;
}

TSharedRef<FJsonObject> Describe(const TArray<float>& Audio)
{
    float Peak = 0, MaxStep = 0;
    bool bFinite = true;
    for (int32 I = 0; I < Audio.Num(); ++I)
    {
        bFinite &= FMath::IsFinite(Audio[I]);
        Peak = FMath::Max(Peak, FMath::Abs(Audio[I]));
        if (I >= 2) MaxStep = FMath::Max(MaxStep, FMath::Abs(Audio[I] - Audio[I - 2]));
    }
    TSharedRef<FJsonObject> Json = MakeShared<FJsonObject>();
    Json->SetNumberField(TEXT("frames"), Audio.Num() / 2);
    Json->SetBoolField(TEXT("finite"), bFinite);
    Json->SetNumberField(TEXT("peak"), Peak);
    Json->SetNumberField(TEXT("rms"), Rms(Audio, 0, Audio.Num() / 2.0 / Rate));
    Json->SetNumberField(TEXT("maxAdjacentStep"), MaxStep);
    return Json;
}

bool WriteAudio(const FString& Directory, const FString& Name, const TArray<float>& Audio)
{
    // Raw interleaved float32 for exact comparison, 16-bit WAV for audition.
    TArray<uint8> Raw;
    Raw.Append(reinterpret_cast<const uint8*>(Audio.GetData()), Audio.Num() * sizeof(float));
    bool bOk = FFileHelper::SaveArrayToFile(Raw, *FPaths::Combine(Directory, Name + TEXT(".f32")));
    TArray<uint8> Wav;
    auto U32 = [&Wav](uint32 V) { for (int32 B = 0; B < 4; ++B) Wav.Add(uint8(V >> (8 * B))); };
    auto U16 = [&Wav](uint16 V) { Wav.Add(uint8(V)); Wav.Add(uint8(V >> 8)); };
    auto Tag = [&Wav](const char* T) { for (int32 B = 0; B < 4; ++B) Wav.Add(uint8(T[B])); };
    const uint32 Bytes = Audio.Num() * 2;
    Tag("RIFF"); U32(36 + Bytes); Tag("WAVE"); Tag("fmt "); U32(16); U16(1); U16(2);
    U32(Rate); U32(Rate * 4); U16(4); U16(16); Tag("data"); U32(Bytes);
    for (float Sample : Audio) U16(uint16(int16(FMath::RoundToInt32(FMath::Clamp(Sample, -1.f, 1.f) * 32767))));
    bOk &= FFileHelper::SaveArrayToFile(Wav, *FPaths::Combine(Directory, Name + TEXT(".wav")));
    return bOk;
}
}

namespace
{
// The showroom car in a game world, through the engine's own audio mixer on a
// non-realtime device (the Movie Render Queue path): USynthComponent, mixer
// source voice and main submix, recorded offline. Nothing reaches a speaker.
TSharedRef<FJsonObject> RenderWorld(FChecks& Checks, const FString& Out)
{
    TSharedRef<FJsonObject> Json = MakeShared<FJsonObject>();
    // Commandlets start without audio; create the manager the engine would.
    FAudioDeviceManager* Manager = FAudioDeviceManager::Get();
    Json->SetBoolField(TEXT("audioDeviceManagerAtStart"), Manager != nullptr);
    if (!Manager)
    {
        FAudioDeviceManager::Initialize();
        Manager = FAudioDeviceManager::Get();
    }
    Json->SetBoolField(TEXT("audioDeviceManager"), Manager != nullptr);
    Checks.Expect(Manager != nullptr, TEXT("engine audio device manager available"));
    if (!Manager) return Json;
    // Silence guard: -DeterministicAudio makes the process's main device
    // non-realtime too, so no device in this run can reach a speaker.
    FAudioDevice* MainDevice = Manager->GetMainAudioDeviceRaw();
    const bool bMainSilent = !MainDevice || MainDevice->IsNonRealtime();
    Json->SetBoolField(TEXT("mainDevicePresent"), MainDevice != nullptr);
    Json->SetBoolField(TEXT("mainDeviceNonRealtime"), MainDevice && MainDevice->IsNonRealtime());
    Checks.Expect(bMainSilent, TEXT("main audio device is non-realtime or absent (silent run)"));
    if (!bMainSilent) return Json;

    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false, TEXT("MaruEngineSynthRenderWorld"));
    FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    FAudioDeviceParams Params;
    Params.Scope = EAudioDeviceScope::Unique;
    Params.bIsNonRealtime = true;
    Params.AssociatedWorld = World;
    FAudioDeviceHandle Device = Manager->RequestAudioDevice(Params);
    Audio::FMixerDevice* Mixer = static_cast<Audio::FMixerDevice*>(Device.GetAudioDevice());
    const bool bNonRealtime = Mixer && Mixer->IsNonRealtime();
    Checks.Expect(bNonRealtime, TEXT("non-realtime audio mixer device created"));
    if (!bNonRealtime) return Json;
    World->SetAudioDevice(Device);
    auto* Platform = static_cast<Audio::FMixerPlatformNonRealtime*>(Mixer->GetAudioMixerPlatform());
    // A bare commandlet world has no GameInstance, so no game mode (and
    // UWorld::SetGameMode dereferences null); the car gets BeginPlay directly.
    World->InitializeActorsForPlay(FURL());
    World->BeginPlay();

    AMaruEngineSynthCar* Car = World->SpawnActor<AMaruEngineSynthCar>(FVector::ZeroVector, FRotator::ZeroRotator);
    Json->SetBoolField(TEXT("worldBegunPlay"), World->HasBegunPlay());
    if (Car && !Car->HasActorBegunPlay()) Car->DispatchBeginPlay();
    Checks.Expect(Car && Car->Engine && Car->Engine->IsPlaying(), TEXT("showroom car spawned and its Engine Synth source plays"));
    if (!Car) return Json;
    Json->SetNumberField(TEXT("deviceSampleRate"), Mixer->GetSampleRate());

    USoundSubmix& Main = Mixer->GetMainSubmixObject();
    constexpr double Tick = 1.0 / 60.0;
    struct FSegment { const TCHAR* Name; double Seconds; TFunction<void()> Begin; };
    Checks.Expect(Car->IsMuted(), TEXT("showroom car starts muted"));
    const FSegment Segments[] = {
        {TEXT("startMuted"), 1.0, [] {}},
        {TEXT("idle"), 1.5, [Car] { Car->ToggleMute(); }},
        {TEXT("gas"), 3.0, [Car] { Car->SetPedalsHeld(true, false); }},
        {TEXT("brake"), 2.0, [Car] { Car->SetPedalsHeld(false, true); }},
        {TEXT("cabin"), 1.5, [Car] { Car->SetPedalsHeld(true, false); Car->SetView(EMaruEngineSynthListenerView::Cabin); }},
        {TEXT("v8"), 1.5, [Car] { Car->SelectCar(1); }},
        {TEXT("muted"), 1.0, [Car] { Car->ToggleMute(); }},
    };
    double Total = 0;
    for (const FSegment& Segment : Segments) Total += Segment.Seconds;
    Mixer->StartRecording(&Main, Total + 1);
    // Segments are located by the generator's own frame clock: the
    // non-realtime device may render more audio per tick than requested.
    const int64 RecordingStartFrame = Car->Engine->GetRenderedFrame();
    TArray<TPair<FString, TPair<int64, int64>>> Spans;
    double Now = 0;
    int32 Ticks = 0;
    bool bStartedStream = false;
    int64 FramesByCall[3] = {0, 0, 0};
    for (const FSegment& Segment : Segments)
    {
        Segment.Begin();
        const int64 Start = Car->Engine->GetRenderedFrame() - RecordingStartFrame;
        for (int32 Step = 0; Step < FMath::RoundToInt32(Segment.Seconds / Tick); ++Step)
        {
            FApp::SetDeltaTime(Tick);
            FApp::SetCurrentTime(FApp::GetCurrentTime() + Tick);
            const int64 BeforeTick = Car->Engine->GetRenderedFrame();
            World->Tick(LEVELTICK_All, Tick);
            const int64 AfterWorld = Car->Engine->GetRenderedFrame();
            Mixer->Update(true);
            const int64 AfterUpdate = Car->Engine->GetRenderedFrame();
            Platform->RenderAudio(Tick);
            const int64 AfterRender = Car->Engine->GetRenderedFrame();
            if (Ticks >= 30 && Ticks < 90)
            {
                // Which call advances the generator, averaged over one second.
                FramesByCall[0] += AfterWorld - BeforeTick;
                FramesByCall[1] += AfterUpdate - AfterWorld;
                FramesByCall[2] += AfterRender - AfterUpdate;
            }
            ++GFrameCounter;
            Now += Tick;
            if (++Ticks == 30)
            {
                UE_LOG(LogMaruEngineSynthRender, Display, TEXT("After 30 ticks: generator frames %lld, source status %s"),
                    Car->Engine->GetRenderedFrame(), *UEnum::GetValueAsString(Car->Engine->GetSourceStatus()));
                Json->SetNumberField(TEXT("generatorFramesAfter30Ticks"), Car->Engine->GetRenderedFrame());
                if (Car->Engine->GetRenderedFrame() == 0)
                {
                    bStartedStream = Platform->StartAudioStream();
                    UE_LOG(LogMaruEngineSynthRender, Display, TEXT("Started non-realtime stream explicitly: %d"), bStartedStream);
                }
            }
        }
        Spans.Emplace(FString(Segment.Name), TPair<int64, int64>(Start, Car->Engine->GetRenderedFrame() - RecordingStartFrame));
    }
    Json->SetBoolField(TEXT("streamStartedExplicitly"), bStartedStream);
    TSharedRef<FJsonObject> PerCall = MakeShared<FJsonObject>();
    PerCall->SetNumberField(TEXT("worldTick"), FramesByCall[0]);
    PerCall->SetNumberField(TEXT("audioDeviceUpdate"), FramesByCall[1]);
    PerCall->SetNumberField(TEXT("nonRealtimeRenderAudio"), FramesByCall[2]);
    PerCall->SetNumberField(TEXT("requested"), 60 * Tick * Rate);
    Json->SetObjectField(TEXT("generatorFramesPerSecondOfTicksByCall"), PerCall);
    float Channels = 0, SampleRate = 0;
    const Audio::FAlignedFloatBuffer& Recorded = Mixer->StopRecording(&Main, Channels, SampleRate);
    TArray<float> Stereo;
    const int32 ChannelCount = FMath::RoundToInt32(Channels);
    if (ChannelCount >= 2)
        for (int32 Frame = 0; Frame < Recorded.Num() / ChannelCount; ++Frame)
        {
            Stereo.Add(Recorded[Frame * ChannelCount]);
            Stereo.Add(Recorded[Frame * ChannelCount + 1]);
        }
    Json->SetNumberField(TEXT("recordedChannels"), Channels);
    Json->SetNumberField(TEXT("recordedSampleRate"), SampleRate);
    Json->SetNumberField(TEXT("requestedSeconds"), Now);
    Json->SetNumberField(TEXT("renderedSeconds"), Stereo.Num() / 2 / FMath::Max(SampleRate, 1.f));
    Checks.Expect(ChannelCount >= 2 && SampleRate > 0 && Stereo.Num() / 2 >= int32(SampleRate * (Now - 0.5)),
        FString::Printf(TEXT("main submix recorded %d channels at %.0f Hz for %.2f s"), ChannelCount, SampleRate, Stereo.Num() / 2 / FMath::Max(SampleRate, 1.f)));
    TSharedRef<FJsonObject> Levels = MakeShared<FJsonObject>();
    TMap<FString, double> Rms, Crossings;
    for (const auto& Span : Spans)
    {
        // Measure each segment's second half, after pedal and control smoothing
        // and the mixer's buffering.
        const int64 From = (Span.Value.Key + Span.Value.Value) / 2, To = Span.Value.Value;
        const int32 A = int32(From) * 2, B = FMath::Min(int32(To) * 2, Stereo.Num());
        double Sum = 0;
        for (int32 I = A; I < B; ++I) Sum += double(Stereo[I]) * Stereo[I];
        Rms.Add(Span.Key, B > A ? FMath::Sqrt(Sum / double(B - A)) : 0);
        Levels->SetNumberField(Span.Key + TEXT("Rms"), Rms[Span.Key]);
        // Left-channel zero crossings per second: rises with engine speed.
        int32 Zero = 0;
        for (int32 I = A + 2; I < B; I += 2) Zero += (Stereo[I] >= 0) != (Stereo[I - 2] >= 0);
        Crossings.Add(Span.Key, B > A ? Zero / (double(B - A) / 2 / SampleRate) : 0);
        Levels->SetNumberField(Span.Key + TEXT("ZeroCrossingsPerSecond"), Crossings[Span.Key]);
    }
    Json->SetObjectField(TEXT("levels"), Levels);
    Json->SetObjectField(TEXT("audio"), Describe(Stereo));
    Checks.Expect(Describe(Stereo)->GetBoolField(TEXT("finite")), TEXT("mixer output finite"));
    Checks.Expect(Rms.FindRef(TEXT("startMuted")) < 1e-5, TEXT("muted launch is silent through the mixer"));
    Checks.Expect(Rms.FindRef(TEXT("idle")) > 1e-4, TEXT("unmuting makes the idle car audible through the mixer"));
    Checks.Expect(Crossings.FindRef(TEXT("gas")) > Crossings.FindRef(TEXT("idle")) * 2,
        FString::Printf(TEXT("holding gas raises engine speed through the mixer (zero crossings %.0f/s idle, %.0f/s gas)"),
            Crossings.FindRef(TEXT("idle")), Crossings.FindRef(TEXT("gas"))));
    Checks.Expect(Rms.FindRef(TEXT("v8")) > 1e-4, TEXT("switching car keeps the source audible"));
    Checks.Expect(Rms.FindRef(TEXT("muted")) < 1e-5, TEXT("muting again silences the component"));
    Checks.Expect(Car->Engine->GetProcessFailureCount() == 0 && Car->Engine->GetRenderedFrame() > 0,
        FString::Printf(TEXT("generator rendered %lld frames without failures"), Car->Engine->GetRenderedFrame()));
    Json->SetNumberField(TEXT("componentRenderedFrames"), Car->Engine->GetRenderedFrame());
    if (SampleRate == Rate) WriteAudio(Out, TEXT("world-mixer"), Stereo);

    Car->Destroy();
    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return Json;
}
}

UMaruEngineSynthRenderCommandlet::UMaruEngineSynthRenderCommandlet()
{
    IsClient = false;
    IsServer = false;
    IsEditor = true;
    LogToConsole = true;
}

int32 UMaruEngineSynthRenderCommandlet::Main(const FString& Params)
{
    FString Out = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("MaruEngineSynthRender"));
    FParse::Value(*Params, TEXT("out="), Out);
    IFileManager::Get().MakeDirectory(*Out, true);
    FChecks Checks;
    TSharedRef<FJsonObject> Report = MakeShared<FJsonObject>();

    // Generic and generated API at the component boundary.
    {
        UMaruEngineSynthRenderProbe* Probe = NewProbe();
        Probe->AddToRoot();
        Probe->bApplyInitialPreset = true;
        Probe->InitialPreset = EMaruEngineSynthPreset::Rally;
        int32 SampleRate = Rate;
        Checks.Expect(Probe->ProbeInit(SampleRate), TEXT("Init creates a native instance at 48 kHz"));
        Checks.Expect(Probe->GetSourceStatus() == EMaruGameAudioResult::Accepted, TEXT("source status Accepted after Init"));
        Checks.Expect(Probe->GetEngineInduction() == EMaruEngineSynthEngineInduction::Turbo &&
            Probe->GetEngineLayout() == EMaruEngineSynthEngineLayout::Boxer, TEXT("initial preset Rally applied (turbo boxer)"));
        Checks.Expect(Probe->GetModuleParameterPaths().Num() == 29, TEXT("29 canonical parameter paths"));
        double Value = 0;
        Checks.Expect(Probe->SetModuleParameter(TEXT("car.rpm"), 4321) == EMaruGameAudioResult::Accepted &&
            Probe->GetModuleParameter(TEXT("car.rpm"), Value) == EMaruGameAudioResult::Accepted &&
            FMath::IsNearlyEqual(Value, 4321.0, 0.01) && Probe->GetCarRpm() == Value,
            FString::Printf(TEXT("string and generated accessors agree (car.rpm reads back %.6f; controls are stored at float precision)"), Value));
        Checks.Expect(Probe->SetCarRpm(100000) == EMaruGameAudioResult::InvalidValue, TEXT("out-of-range RPM refused"));
        Checks.Expect(Probe->SetModuleParameter(TEXT("car.rpms"), 1) == EMaruGameAudioResult::UnknownParameter, TEXT("unknown path refused"));
        Checks.Expect(Probe->SetListenerView(EMaruEngineSynthListenerView::PassBy) == EMaruGameAudioResult::Accepted &&
            Probe->GetListenerView() == EMaruEngineSynthListenerView::PassBy, TEXT("listener view enum round trip"));
        Checks.Expect(Probe->ApplyPreset(EMaruEngineSynthPreset::Twin) == EMaruGameAudioResult::Accepted &&
            Probe->GetEngineCylinders() == 2, TEXT("ApplyPreset Twin sets two cylinders"));
        Checks.Expect(UMaruEngineSynthComponent::GetPresetId(EMaruEngineSynthPreset::Flatplane) == TEXT("flatplane"), TEXT("preset ID kept exactly"));
        ISoundGeneratorPtr First = Probe->ProbeGenerator(GeneratorParams());
        ISoundGeneratorPtr Second = Probe->ProbeGenerator(GeneratorParams());
        Checks.Expect(First.IsValid() && !Second.IsValid() && Probe->GetSourceStatus() == EMaruGameAudioResult::GeneratorBusy,
            TEXT("one generator per instance; a second is refused as GeneratorBusy"));
        FSoundGeneratorInitParams Mono = GeneratorParams();
        Mono.NumChannels = 1;
        First.Reset();
        Checks.Expect(!Probe->ProbeGenerator(Mono).IsValid() && Probe->GetSourceStatus() == EMaruGameAudioResult::UnsupportedFormat,
            TEXT("mono generator refused as UnsupportedFormat"));
        Probe->RemoveFromRoot();
        Probe->MarkAsGarbage();
    }

    // Same stages as the native boundary test (tests/engine-synth-binding.test.cpp).
    using P = UMaruEngineSynthRenderProbe;
    const TArray<FStage> Telemetry = {
        {1, {[](P& S) { return S.SetDriveMode(EMaruEngineSynthDriveMode::Game); }, [](P& S) { return S.SetCarRpm(900); },
             [](P& S) { return S.SetCarThrottle(0); }, [](P& S) { return S.SetCarGear(1); }, [](P& S) { return S.SetCarSpeed(0); }}},
        {1, {[](P& S) { return S.SetCarRpm(6000); }, [](P& S) { return S.SetCarThrottle(1); },
             [](P& S) { return S.SetCarGear(3); }, [](P& S) { return S.SetCarSpeed(100); }}},
        {1, {[](P& S) { return S.SetCarRpm(3500); }, [](P& S) { return S.SetCarThrottle(0); }, [](P& S) { return S.SetCarSpeed(65); }}},
        {1, {[](P& S) { return S.SetMasterLevel(0); }}},
    };
    const TArray<FStage> Drive = {
        {1, {[](P& S) { return S.SetCarThrottle(0); }, [](P& S) { return S.SetCarBrake(0); }}},
        {3, {[](P& S) { return S.SetCarThrottle(1); }}},
        {2, {[](P& S) { return S.SetCarThrottle(0); }, [](P& S) { return S.SetCarBrake(1); }}},
    };
    TArray<FStage> Cabin = Drive;
    Cabin[0].Controls.Add([](P& S) { return S.SetListenerView(EMaruEngineSynthListenerView::Cabin); });
    auto Preset = [](EMaruEngineSynthPreset Value) { return [Value](P& S) { return S.ApplyPreset(Value); }; };

    const FRun Game = Render(nullptr, Telemetry);
    const FRun V8 = Render(Preset(EMaruEngineSynthPreset::V8), Drive);
    const FRun Hatch = Render(Preset(EMaruEngineSynthPreset::Hatchback), Drive);
    const FRun V8Cabin = Render(Preset(EMaruEngineSynthPreset::V8), Cabin);
    for (const FRun* Run : {&Game, &V8, &Hatch, &V8Cabin})
        Checks.Expect(Run->bGenerated && Run->Refusals == 0, TEXT("render accepted every control and callback"));

    const double Idle = Rms(Game.Audio, 0.75, 1), Rev = Rms(Game.Audio, 1.75, 2), Lift = Rms(Game.Audio, 2.75, 3), Muted = Rms(Game.Audio, 3.75, 4);
    Checks.Expect(Idle > 1e-4 && Rev > 1e-4 && Lift > 1e-4, TEXT("telemetry stages are audible"));
    Checks.Expect(Muted < 1e-6, TEXT("master level 0 silences the source"));
    const double DriveIdle = Rms(V8.Audio, 0.5, 1), DriveGas = Rms(V8.Audio, 3, 4), DriveBrake = Rms(V8.Audio, 5, 6);
    Checks.Expect(DriveGas > DriveIdle * 1.2, TEXT("gas raises the V8 level in Drive mode"));
    const double CarDifference = DifferenceRms(V8.Audio, Hatch.Audio, 0, 6);
    const double ViewDifference = DifferenceRms(V8.Audio, V8Cabin.Audio, 0, 6);
    Checks.Expect(CarDifference > 1e-3, TEXT("V8 and hot hatch sound different"));
    Checks.Expect(ViewDifference > 1e-3, TEXT("exhaust and cabin perspectives sound different"));

    Report->SetObjectField(TEXT("world"), RenderWorld(Checks, Out));

    TSharedRef<FJsonObject> Renders = MakeShared<FJsonObject>();
    const TPair<const TCHAR*, const FRun*> Named[] = {
        {TEXT("game-telemetry"), &Game}, {TEXT("drive-v8"), &V8}, {TEXT("drive-hatchback"), &Hatch}, {TEXT("drive-v8-cabin"), &V8Cabin}};
    for (const auto& Entry : Named)
    {
        TSharedRef<FJsonObject> Item = Describe(Entry.Value->Audio);
        Checks.Expect(Item->GetBoolField(TEXT("finite")) && Item->GetNumberField(TEXT("peak")) < 1, FString::Printf(TEXT("%s finite and below full scale"), Entry.Key));
        Checks.Expect(WriteAudio(Out, Entry.Key, Entry.Value->Audio), FString::Printf(TEXT("%s written"), Entry.Key));
        Renders->SetObjectField(Entry.Key, Item);
    }
    TSharedRef<FJsonObject> Levels = MakeShared<FJsonObject>();
    Levels->SetNumberField(TEXT("telemetryIdleRms"), Idle);
    Levels->SetNumberField(TEXT("telemetryRevRms"), Rev);
    Levels->SetNumberField(TEXT("telemetryLiftRms"), Lift);
    Levels->SetNumberField(TEXT("telemetryMutedRms"), Muted);
    Levels->SetNumberField(TEXT("driveIdleRms"), DriveIdle);
    Levels->SetNumberField(TEXT("driveGasRms"), DriveGas);
    Levels->SetNumberField(TEXT("driveBrakeRms"), DriveBrake);
    Levels->SetNumberField(TEXT("v8VersusHatchbackRms"), CarDifference);
    Levels->SetNumberField(TEXT("exhaustVersusCabinRms"), ViewDifference);

    Report->SetStringField(TEXT("format"), TEXT("maru-unreal-engine-synth-render/v1"));
    Report->SetStringField(TEXT("engineVersion"), FEngineVersion::Current().ToString());
    Report->SetStringField(TEXT("path"), TEXT("UMaruEngineSynthComponent::Init -> CreateSoundGenerator -> ISoundGenerator::OnGenerateAudio, generated Blueprint API, no audio device"));
    Report->SetNumberField(TEXT("sampleRate"), Rate);
    TArray<TSharedPtr<FJsonValue>> Sizes;
    for (int32 Frames : CallbackFrames) Sizes.Add(MakeShared<FJsonValueNumber>(Frames));
    Report->SetArrayField(TEXT("callbackFrames"), Sizes);
    Report->SetObjectField(TEXT("renders"), Renders);
    Report->SetObjectField(TEXT("levels"), Levels);
    TArray<TSharedPtr<FJsonValue>> Failed;
    for (const FString& Failure : Checks.Failures) Failed.Add(MakeShared<FJsonValueString>(Failure));
    Report->SetArrayField(TEXT("failures"), Failed);
    Report->SetBoolField(TEXT("ok"), Checks.Failures.IsEmpty());
    FString Json;
    const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Json);
    FJsonSerializer::Serialize(Report, Writer);
    FFileHelper::SaveStringToFile(Json, *FPaths::Combine(Out, TEXT("render.json")));
    UE_LOG(LogMaruEngineSynthRender, Display, TEXT("Maru Engine Synth render: %d failure(s); report %s"),
        Checks.Failures.Num(), *FPaths::Combine(Out, TEXT("render.json")));
    return Checks.Failures.IsEmpty() ? 0 : 1;
}
