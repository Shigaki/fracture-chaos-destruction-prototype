// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UNSWaypointSubsystem.generated.h"

class AUNSWaypointBase;

/**
 * 
 */
UCLASS()
class UNSTABLE_API UUNSWaypointSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	public:
		void RegisterWaypoint(AUNSWaypointBase* Waypoint);
		void UnregisterWaypoint(AUNSWaypointBase* Waypoint);

		UFUNCTION(BlueprintCallable)
		TArray<APlayerController*> GetCurrentParty() const;

		UFUNCTION(BlueprintCallable)
		int GetCurrentPartySize() const;

	private:
		UPROPERTY()
		TArray<TObjectPtr<AUNSWaypointBase>> ActiveWaypoints;
};
