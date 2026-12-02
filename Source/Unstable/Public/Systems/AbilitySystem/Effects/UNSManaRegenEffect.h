// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "UNSManaRegenEffect.generated.h"

// Infinite, periodic GE that regenerates Mana over time — applied once in
// AUNSPlayerCharacter::PossessedBy alongside DefaultAttributesEffect and left running permanently.
UCLASS()
class UNSTABLE_API UUNSManaRegenEffect : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UUNSManaRegenEffect();
};
