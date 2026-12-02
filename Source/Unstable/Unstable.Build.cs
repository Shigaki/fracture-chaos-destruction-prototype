// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class Unstable : ModuleRules
{
	public Unstable(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] 
		{ 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"UMG",
			"DeveloperSettings",
			"GameplayAbilities", 
			"GameplayTags", 
			"GameplayTasks",
			"EnhancedInput",
			"OnlineSubsystem",
			"OnlineSubsystemSteam",
			"OnlineSubsystemUtils",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"AIModule",
			"GeometryCollectionEngine",
			"FieldSystemEngine",
			"NavigationSystem",
			"ModelViewViewModel",
			"CommonUI",
			"CommonInput"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Chaos",
			"ChaosSolverEngine"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
