// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class ImmerseDemo_UE554Target : TargetRules
{
	public ImmerseDemo_UE554Target(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		ExtraModuleNames.Add("ImmerseDemo_UE554");
		ExtraModuleNames.Add("ImmerseApiHelper");
	}
}
