#include "MaruEngineSynthCar.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "InputCoreTypes.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
// Body-relative camera stations (Unreal units, car faces +X). Each pairs a
// camera position with the point it looks at; the module's Listener control
// owns how that perspective sounds.
struct FStation { FVector Location; FVector Target; };
FStation Station(EMaruEngineSynthListenerView View)
{
    switch (View)
    {
        case EMaruEngineSynthListenerView::EngineBay: return {{360, 0, 185}, {90, 0, 70}};
        case EMaruEngineSynthListenerView::Cabin: return {{-25, -38, 122}, {400, -38, 105}};
        case EMaruEngineSynthListenerView::PassBy: return {{150, -1100, 120}, {0, 0, 70}};
        case EMaruEngineSynthListenerView::Exhaust:
        default: return {{-620, 160, 95}, {0, 0, 60}};
    }
}

float Approach(float Value, float Target, float Seconds, float DeltaSeconds)
{
    return Target + (Value - Target) * FMath::Exp(-DeltaSeconds / FMath::Max(Seconds, 0.01f));
}
}

AMaruEngineSynthCar::AMaruEngineSynthCar()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessPlayer = EAutoReceiveInput::Player0;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    const FLinearColor Paint(0.55f, 0.06f, 0.04f), Glass(0.05f, 0.07f, 0.09f), Tyre(0.02f, 0.02f, 0.02f);
    // Presentation only: a blocky parked car built from engine basic shapes.
    AddPart(TEXT("Body"), Cube.Object, {0, 0, 58}, {4.2, 1.8, 0.62}, FRotator::ZeroRotator, Paint);
    AddPart(TEXT("Cabin"), Cube.Object, {-30, 0, 112}, {2.1, 1.55, 0.5}, FRotator::ZeroRotator, Glass);
    for (int32 Wheel = 0; Wheel < 4; ++Wheel)
    {
        const FVector At(Wheel < 2 ? 135 : -135, Wheel % 2 ? 88 : -88, 34);
        AddPart(*FString::Printf(TEXT("Wheel%d"), Wheel), Cylinder.Object, At, {0.68, 0.68, 0.26}, {0, 0, 90}, Tyre);
    }

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(RootComponent);
    Camera->SetFieldOfView(70);

    Engine = CreateDefaultSubobject<UMaruEngineSynthComponent>(TEXT("EngineSynth"));
    Engine->SetupAttachment(RootComponent);
    Engine->bApplyInitialPreset = true;
    Engine->InitialPreset = EMaruEngineSynthPreset::Hatchback;
}

void AMaruEngineSynthCar::AddPart(const TCHAR* Name, UStaticMesh* Mesh, const FVector& Location,
    const FVector& Scale, const FRotator& Rotation, const FLinearColor& Color)
{
    UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
    Part->SetupAttachment(RootComponent);
    if (Mesh) Part->SetStaticMesh(Mesh);
    Part->SetRelativeLocationAndRotation(Location, Rotation);
    Part->SetRelativeScale3D(Scale);
    Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Parts.Add(Part);
    PartColors.Add(Color);
}

void AMaruEngineSynthCar::BeginPlay()
{
    Super::BeginPlay();
    for (int32 Index = 0; Index < Parts.Num(); ++Index)
        if (UMaterialInstanceDynamic* Material = Parts[Index]->CreateDynamicMaterialInstance(0))
            Material->SetVectorParameterValue(TEXT("Color"), PartColors[Index]);
    SelectedCar = Cars.Num() ? FMath::Clamp(SelectedCar, 0, Cars.Num() - 1) : 0;
    if (Cars.Num()) Engine->InitialPreset = Cars[SelectedCar];
    // Host gain is set before the source starts, so a muted launch is silent
    // from its first buffer. The module keeps running underneath.
    bMuted = bStartMuted;
    Engine->SetVolumeMultiplier(bMuted ? 0.f : 1.f);
    Engine->Start();
    LastResult = Engine->GetSourceStatus();
    ApplySelection();
    UE_LOG(LogTemp, Display, TEXT("Maru Engine Synth showroom car: source %s, preset %s, %s"),
        *StaticEnum<EMaruGameAudioResult>()->GetNameStringByValue(static_cast<int64>(LastResult)),
        Cars.IsValidIndex(SelectedCar) ? *UMaruEngineSynthComponent::GetPresetId(Cars[SelectedCar]) : TEXT("none"),
        bMuted ? TEXT("muted") : TEXT("sound on"));
}

void AMaruEngineSynthCar::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    if (!bShowroomKeys || !Input) return;
    auto Bind = [Input](const FKey& Key, EInputEvent Event, TFunction<void()> Action)
    {
        FInputKeyBinding Binding(FInputChord(Key), Event);
        Binding.KeyDelegate.GetDelegateForManualSet().BindLambda(MoveTemp(Action));
        Input->KeyBindings.Add(MoveTemp(Binding));
    };
    for (const FKey& Key : {EKeys::W, EKeys::Up})
    {
        Bind(Key, IE_Pressed, [this] { GasPressed(); });
        Bind(Key, IE_Released, [this] { GasReleased(); });
    }
    for (const FKey& Key : {EKeys::S, EKeys::Down})
    {
        Bind(Key, IE_Pressed, [this] { BrakePressed(); });
        Bind(Key, IE_Released, [this] { BrakeReleased(); });
    }
    const FKey Numbers[] = {EKeys::One, EKeys::Two, EKeys::Three};
    const FKey Keypad[] = {EKeys::NumPadOne, EKeys::NumPadTwo, EKeys::NumPadThree};
    for (int32 Index = 0; Index < 3; ++Index)
    {
        Bind(Numbers[Index], IE_Pressed, [this, Index] { SelectCar(Index); });
        Bind(Keypad[Index], IE_Pressed, [this, Index] { SelectCar(Index); });
    }
    Bind(EKeys::C, IE_Pressed, [this] { CycleView(); });
    Bind(EKeys::SpaceBar, IE_Pressed, [this] { SetAutoLap(!bAutoLap); });
    Bind(EKeys::Q, IE_Pressed, [this] { ShiftManual(-1); });
    Bind(EKeys::E, IE_Pressed, [this] { ShiftManual(1); });
    Bind(EKeys::R, IE_Pressed, [this] { ReleaseControls(); });
    Bind(EKeys::M, IE_Pressed, [this] { ToggleMute(); });
}

void AMaruEngineSynthCar::SelectCar(int32 Index)
{
    if (!Cars.IsValidIndex(Index)) return;
    SelectedCar = Index;
    ApplySelection();
}

void AMaruEngineSynthCar::SetView(EMaruEngineSynthListenerView NewView)
{
    View = NewView;
    LastResult = Engine->SetListenerView(View);
    PlaceCamera();
}

void AMaruEngineSynthCar::CycleView()
{
    SetView(static_cast<EMaruEngineSynthListenerView>((static_cast<uint8>(View) + 1) % 4));
}

void AMaruEngineSynthCar::SetAutoLap(bool bEnabled)
{
    bAutoLap = bEnabled;
    LastResult = Engine->SetDriveMode(bAutoLap ? EMaruEngineSynthDriveMode::AutoLap : EMaruEngineSynthDriveMode::Drive);
    SentGas = SentBrake = -1; // Resend pedals when Drive resumes.
}

void AMaruEngineSynthCar::SetPedalsHeld(bool bGas, bool bBrake)
{
    bGasHeld = bGas;
    bBrakeHeld = bBrake;
}

void AMaruEngineSynthCar::ShiftManual(int32 Delta)
{
    if (bAutoLap) return;
    if (!bManualGears)
    {
        bManualGears = true;
        ManualGear = FMath::Max(1, Engine->GetCarGear());
        Engine->SetDriveGearbox(EMaruEngineSynthDriveGearbox::Manual);
    }
    ManualGear = FMath::Clamp(ManualGear + Delta, 0, 6);
    LastResult = Engine->SetCarGear(ManualGear);
}

void AMaruEngineSynthCar::ReleaseControls()
{
    bGasHeld = bBrakeHeld = false;
    bManualGears = false;
    LastResult = Engine->SetDriveGearbox(EMaruEngineSynthDriveGearbox::Automatic);
}

void AMaruEngineSynthCar::ToggleMute()
{
    bMuted = !bMuted;
    Engine->SetVolumeMultiplier(bMuted ? 0.f : 1.f); // Host gain; the module keeps running.
}

void AMaruEngineSynthCar::ApplySelection()
{
    if (Cars.IsValidIndex(SelectedCar))
        LastResult = Engine->ApplyPreset(Cars[SelectedCar]);
    // A car keeps the visitor's perspective, mode and gearbox choices.
    Engine->SetListenerView(View);
    Engine->SetDriveMode(bAutoLap ? EMaruEngineSynthDriveMode::AutoLap : EMaruEngineSynthDriveMode::Drive);
    if (bManualGears)
    {
        Engine->SetDriveGearbox(EMaruEngineSynthDriveGearbox::Manual);
        Engine->SetCarGear(ManualGear);
    }
    SentGas = SentBrake = -1;
    PlaceCamera();
}

void AMaruEngineSynthCar::PlaceCamera()
{
    const FStation At = Station(View);
    Camera->SetRelativeLocationAndRotation(At.Location, (At.Target - At.Location).Rotation());
}

void AMaruEngineSynthCar::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    // Braking overrides gas, as in the Unity showroom.
    const float GasTarget = bGasHeld && !bBrakeHeld ? 1.f : 0.f;
    const float BrakeTarget = bBrakeHeld ? 1.f : 0.f;
    Gas = Approach(Gas, GasTarget, GasTarget > Gas ? PressSeconds : ReleaseSeconds, DeltaSeconds);
    Brake = Approach(Brake, BrakeTarget, BrakeTarget > Brake ? PressSeconds : ReleaseSeconds, DeltaSeconds);
    if (Gas < 1e-3f && GasTarget == 0) Gas = 0;
    if (Brake < 1e-3f && BrakeTarget == 0) Brake = 0;
    if (bAutoLap || Engine->GetSourceStatus() != EMaruGameAudioResult::Accepted) return;
    if (FMath::Abs(Gas - SentGas) > 1e-4f)
    {
        LastResult = Engine->SetCarThrottle(Gas);
        SentGas = Gas;
    }
    if (FMath::Abs(Brake - SentBrake) > 1e-4f)
    {
        LastResult = Engine->SetCarBrake(Brake);
        SentBrake = Brake;
    }
}

TArray<FString> AMaruEngineSynthCar::DescribeState() const
{
    const UEnum* Presets = StaticEnum<EMaruEngineSynthPreset>();
    const UEnum* Views = StaticEnum<EMaruEngineSynthListenerView>();
    const FString Car = Cars.IsValidIndex(SelectedCar)
        ? Presets->GetDisplayNameTextByValue(static_cast<int64>(Cars[SelectedCar])).ToString() : TEXT("-");
    TArray<FString> Lines;
    Lines.Add(FString::Printf(TEXT("Maru Engine Synth  |  %s  |  %s  |  %s"), *Car,
        *Views->GetDisplayNameTextByValue(static_cast<int64>(View)).ToString(),
        bMuted ? TEXT("MUTED  |  M to unmute") : TEXT("Sound on  |  M to mute")));
    Lines.Add(bAutoLap ? FString(TEXT("Auto lap: the module drives its own pedals"))
        : FString::Printf(TEXT("Gas %3.0f%%   Brake %3.0f%%   Gear %s"), Gas * 100, Brake * 100,
            bManualGears ? *FString::FromInt(ManualGear) : TEXT("auto")));
    const EMaruGameAudioResult Status = Engine->GetSourceStatus();
    Lines.Add(FString::Printf(TEXT("Source %s  |  frame %lld  |  last control %s"),
        *StaticEnum<EMaruGameAudioResult>()->GetNameStringByValue(static_cast<int64>(Status)),
        Engine->GetRenderedFrame(),
        *StaticEnum<EMaruGameAudioResult>()->GetNameStringByValue(static_cast<int64>(LastResult))));
    Lines.Add(TEXT("M sound  W/Up gas  S/Down brake  1-3 car  C perspective  Space auto lap  Q/E gears  R release"));
    return Lines;
}
