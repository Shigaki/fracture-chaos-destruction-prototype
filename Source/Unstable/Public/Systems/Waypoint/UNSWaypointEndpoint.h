// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UNSWaypointEndpoint.generated.h"

class UArrowComponent;
class UCapsuleComponent;

UCLASS()
class UNSTABLE_API AUNSWaypointEndpoint : public AActor
{
	GENERATED_BODY()

	public:
		AUNSWaypointEndpoint();

		FTransform GetSpawnTransform() const { return GetActorTransform(); }

	private:
		UPROPERTY(VisibleAnywhere)
		TObjectPtr<UCapsuleComponent> DebugCapsule;

		UPROPERTY(VisibleAnywhere)
		TObjectPtr<UArrowComponent> FacingArrow;
};
