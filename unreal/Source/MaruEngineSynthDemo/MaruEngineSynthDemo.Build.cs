using UnrealBuildTool;

public class MaruEngineSynthDemo : ModuleRules
{
    public MaruEngineSynthDemo(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "AudioMixer", "AudioMixerCore", "NonRealtimeAudioRenderer", "Json", "MaruGameAudio" });
    }
}
