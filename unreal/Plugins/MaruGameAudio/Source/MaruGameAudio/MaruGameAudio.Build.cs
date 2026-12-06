using UnrealBuildTool;
using System;
using System.IO;

public class MaruGameAudio : ModuleRules
{
    public MaruGameAudio(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "AudioMixer", "InputCore" });
        if (Target.Platform != UnrealTargetPlatform.Mac ||
            !Target.Architecture.ToString().Equals("arm64", StringComparison.OrdinalIgnoreCase))
            throw new BuildException("Maru Game Audio currently admits macOS arm64 only.");
        string Native = Path.GetFullPath(Path.Combine(ModuleDirectory, "../../ThirdParty/MaruGame"));
        string Manifest = Path.Combine(Native, "library.txt");
        if (!File.Exists(Manifest))
            throw new BuildException("Missing verified native source package; run unreal/export-game.mjs.");
        string LibraryName = File.ReadAllText(Manifest).Trim();
        if (Path.GetFileName(LibraryName) != LibraryName || !LibraryName.EndsWith(".dylib", StringComparison.Ordinal))
            throw new BuildException("Invalid native library manifest.");
        string Library = Path.GetFullPath(Path.Combine(ModuleDirectory, "../../Binaries/Mac", LibraryName));
        if (!File.Exists(Library) || !File.Exists(Path.Combine(Native, "include", "MaruGameIdentity.h")))
            throw new BuildException("Incomplete native game source package.");
        PrivateIncludePaths.Add(Path.Combine(Native, "include"));
        PublicAdditionalLibraries.Add(Library);
        RuntimeDependencies.Add(Library);
    }
}
