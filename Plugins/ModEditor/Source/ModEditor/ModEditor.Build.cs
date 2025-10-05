// Copyright © 2021-2025, Dominique Lorre, All rights reserved

using UnrealBuildTool;

public class ModEditor : ModuleRules
{
	public ModEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicIncludePaths.AddRange(
			new string[] {
				// ... add public include paths required here ...
			}
			);
				
		
		PrivateIncludePaths.AddRange(
			new string[] {
				// ... add other private include paths required here ...
			}
			);
			
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Blutility",
                "Core",
                "EditorScriptingUtilities",
                "UMG",
				"UMGEditor",
                "PluginBrowser",
				// ... add other public dependencies that you statically link with here ...
			}
			);


		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Projects",
				"InputCore",
				"EditorFramework",
				"UnrealEd",
                "EditorSubsystem",
                "ToolMenus",
				"CoreUObject",
				"Engine",
				"IoStoreUtilities",
				"PakFile",
				"PakFileUtilities",
				"PluginBrowser",
				"Slate",
				"SlateCore",
				// ... add private dependencies that you statically link with here ...	
			}
			);
		
		
		DynamicallyLoadedModuleNames.AddRange(
			new string[]
			{
				// ... add any modules that your module loads dynamically here ...
			}
			);
	}
}
