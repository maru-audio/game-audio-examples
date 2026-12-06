#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "MaruEngineSynthDemoGameMode.generated.h"

/** Draws the showroom car's state and keys; text only, no assets. */
UCLASS()
class MARUGAMEAUDIO_API AMaruEngineSynthDemoHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};

/** Spawns the showroom car as the player's pawn and shows its HUD. */
UCLASS(meta = (DisplayName = "Maru Engine Synth Demo Game Mode"))
class MARUGAMEAUDIO_API AMaruEngineSynthDemoGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AMaruEngineSynthDemoGameMode();
};
