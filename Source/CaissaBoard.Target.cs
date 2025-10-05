// Copyright © 2021-2025, Dominique Lorre, All rights reserved

using UnrealBuildTool;
using System.Collections.Generic;

public class CaissaBoardTarget : TargetRules
{
	public CaissaBoardTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
		ExtraModuleNames.Add("CaissaBoard");
	}
}
