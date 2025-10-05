// Copyright © 2021-2025, Dominique Lorre, All rights reserved

using UnrealBuildTool;
using System.Collections.Generic;

public class CaissaBoardEditorTarget : TargetRules
{
	public CaissaBoardEditorTarget( TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
		ExtraModuleNames.AddRange(new string[] { "CaissaBoard", "CaissaBoardEditor" });
	}
}
