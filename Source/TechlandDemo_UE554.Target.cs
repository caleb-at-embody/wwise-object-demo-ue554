// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class TechlandDemo_UE554Target : TargetRules
{
	public TechlandDemo_UE554Target(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		ExtraModuleNames.Add("TechlandDemo_UE554");
		ExtraModuleNames.Add("ImmerseApiHelper");
	}
}
