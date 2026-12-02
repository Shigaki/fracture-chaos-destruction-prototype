// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UNSWaypointEnums.h"
#include "Engine/DeveloperSettings.h"
#include "UNSWaypointSettings.generated.h"

/**
 * 
 */
UCLASS(Config=Game, DefaultConfig, meta = (DisplayName="UNS Waypoint Settings"))
class UNSTABLE_API UUNSWaypointSettings : public UDeveloperSettings
{
	GENERATED_BODY()

	public:
		UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Waypoint")
		EWaypointMode WaypointMode = EWaypointMode::AllPlayers;

		UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Waypoint")
		float PartyGracePeriod = 3.0f;

		UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Waypoint")
		bool bAutoDisableWaypointOnUsage = true;
};
