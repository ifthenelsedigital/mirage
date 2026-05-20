// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Mirage : ModuleRules
{
	public Mirage(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] 
		{ "Core", "CoreUObject", "Engine", "InputCore", "HeadMountedDisplay", "Niagara", "AIModule", "NavigationSystem", "GameplayTasks", "UMG"});
	}
}
