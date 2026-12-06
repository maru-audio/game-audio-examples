#include "MaruEngineSynthComponent.h"

// In your Actor: UPROPERTY() UMaruEngineSynthComponent* Sound, created in the constructor,
// and the game values Rpm, Throttle it updates.
void AMyActor::BeginPlay()
{
    Super::BeginPlay();
    Sound->InitialParameters.Add(TEXT("drive.mode"), 0.0); // Game
    Sound->Start();
}

void AMyActor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Sound->SetCarRpm(Rpm); // 600–9000 rpm
    Sound->SetCarThrottle(Throttle); // 0–1 fraction
}
