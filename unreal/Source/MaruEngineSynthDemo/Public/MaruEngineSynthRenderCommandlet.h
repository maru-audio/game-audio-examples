#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "MaruEngineSynthComponent.h"
#include "MaruEngineSynthRenderCommandlet.generated.h"

/**
 * Test access to the protected USynthComponent lifecycle. The commandlet drives
 * the plugin's real component, generator and generated Blueprint API without
 * an audio device, so the render is offline and silent.
 */
UCLASS(NotBlueprintable)
class UMaruEngineSynthRenderProbe : public UMaruEngineSynthComponent
{
    GENERATED_BODY()

public:
    bool ProbeInit(int32& SampleRate) { return Init(SampleRate); }
    ISoundGeneratorPtr ProbeGenerator(const FSoundGeneratorInitParams& Params) { return CreateSoundGenerator(Params); }
};

/**
 * UnrealEditor-Cmd <project> -run=MaruEngineSynthRender [-out=<dir>]
 * Renders Engine Synth through the plugin inside the Editor process, measures
 * it and writes WAV/raw audio plus render.json. Exit code 0 only when every
 * check passes.
 */
UCLASS()
class UMaruEngineSynthRenderCommandlet : public UCommandlet
{
    GENERATED_BODY()

public:
    UMaruEngineSynthRenderCommandlet();
    virtual int32 Main(const FString& Params) override;
};
