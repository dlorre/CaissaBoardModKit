// Copyright © 2021-2025, Dominique Lorre, All rights reserved

using UnrealBuildTool;

public class CaissaBoard : ModuleRules
{
    public CaissaBoard(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "CinematicCamera",
            "Core",
            "CoreUObject",
            "Engine",
            "EngineSettings",
            "InputCore",
            "EnhancedInput",
        });
    }
}
