// Copyright © 2021-2025, Dominique Lorre, All rights reserved

using UnrealBuildTool;

public class CaissaBoardEditor : ModuleRules
{
    public CaissaBoardEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicIncludePaths.AddRange(
            new string[] {
                "CaissaBoardEditor"
            }
        );


        PublicDependencyModuleNames.AddRange(new string[] {
            "CaissaBoard",
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
        });


        PrivateDependencyModuleNames.AddRange(new string[] {
            "ContentBrowserData",
            "EditorSubsystem",
            "UnrealEd"
        });


 

        // Uncomment if you are using Slate UI
        // PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
    }
}
