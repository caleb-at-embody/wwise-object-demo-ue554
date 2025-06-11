// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class TechlandDemo_UE554EditorTarget : TargetRules
{
	public TechlandDemo_UE554EditorTarget( TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		ExtraModuleNames.Add("TechlandDemo_UE554");
		ExtraModuleNames.Add("ImmerseApiHelper");
	}
}
