// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Commons/UNSChargedAbility.h"
#include "UNSThrowHeldItemAbility.generated.h"

/**
 * 
 */
UCLASS()
class UNSTABLE_API UUNSThrowHeldItemAbility : public UUNSChargedAbility
{
	GENERATED_BODY()

	public:
		UUNSThrowHeldItemAbility();
		
		virtual void OnConfirmAction(FGameplayEventData Payload) override;
		virtual void OnCancelAction(FGameplayEventData Payload) override;
};
