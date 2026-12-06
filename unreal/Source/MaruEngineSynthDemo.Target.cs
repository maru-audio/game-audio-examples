using UnrealBuildTool;

public class MaruEngineSynthDemoTarget : TargetRules
{
    public MaruEngineSynthDemoTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("MaruEngineSynthDemo");
    }
}
