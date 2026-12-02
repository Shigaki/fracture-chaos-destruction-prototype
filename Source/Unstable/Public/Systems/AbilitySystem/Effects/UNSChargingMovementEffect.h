// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "UNSChargingMovementEffect.generated.h"

// Roots the avatar in place (MoveSpeedMultiplier x0) for the duration of a charged attack —
// applied on press, removed when the charge resolves (landed/whiffed/cancelled). Default effect
// assigned to UUNSChargedAttackAbility::ChargingMovementEffect; swap for a partial-slow effect
// per-instance if a design wants strafing-while-charging instead of a full root.
UCLASS()
class UNSTABLE_API UUNSChargingMovementEffect : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UUNSChargingMovementEffect();
};
