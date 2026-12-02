// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Commons/UNSBaseAbility.h"
#include "UNSInteractAbility.generated.h"

/**
 * 
 */
UCLASS()
class UNSTABLE_API UUNSInteractAbility : public UUNSBaseAbility
{
	GENERATED_BODY()

	public:
		UUNSInteractAbility();

		virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

		bool TryActivateTargetAbility(AActor* Target, const FGameplayTagContainer& Tags);
};
