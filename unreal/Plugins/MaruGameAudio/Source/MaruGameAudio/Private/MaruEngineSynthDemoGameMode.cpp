#include "MaruEngineSynthDemoGameMode.h"
#include "MaruEngineSynthCar.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "GameFramework/PlayerController.h"

void AMaruEngineSynthDemoHUD::DrawHUD()
{
    Super::DrawHUD();
    const APlayerController* Player = GetOwningPlayerController();
    const AMaruEngineSynthCar* Car = Player ? Cast<AMaruEngineSynthCar>(Player->GetPawn()) : nullptr;
    if (!Car || !Canvas) return;
    UFont* Font = GEngine ? GEngine->GetMediumFont() : nullptr;
    float Y = 24;
    for (const FString& Line : Car->DescribeState())
    {
        DrawText(Line, FLinearColor(0.92f, 0.92f, 0.88f), 24, Y, Font, 1.f);
        Y += 22;
    }
}

AMaruEngineSynthDemoGameMode::AMaruEngineSynthDemoGameMode()
{
    DefaultPawnClass = AMaruEngineSynthCar::StaticClass();
    HUDClass = AMaruEngineSynthDemoHUD::StaticClass();
}
