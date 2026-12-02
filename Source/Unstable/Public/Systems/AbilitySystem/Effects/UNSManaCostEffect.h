// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "UNSManaCostEffect.generated.h"

// Instant GE that subtracts a SetByCaller (Data.ManaCost) amount from Mana. One class serves every
// Special (Light/Heavy Charged) instance — each configures its own cost via
// UUNSChargedAttackAbility::ManaCost, passed in as a negative SetByCaller magnitude on apply.
UCLASS()
class UNSTABLE_API UUNSManaCostEffect : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UUNSManaCostEffect();
};
