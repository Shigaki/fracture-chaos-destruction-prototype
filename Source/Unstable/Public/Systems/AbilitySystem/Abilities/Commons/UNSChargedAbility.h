// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UNSBaseAbility.h"
#include "UNSChargedAbility.generated.h"

/**
 * 
 */
UCLASS()
class UNSTABLE_API UUNSChargedAbility : public UUNSBaseAbility
{
	GENERATED_BODY()

	public:
		UUNSChargedAbility();

	protected:
		FGameplayAbilitySpecHandle CachedHandle;
		const FGameplayAbilityActorInfo* CachedActorInfo = nullptr;
		FGameplayAbilityActivationInfo CachedActivationInfo;
		const FGameplayEventData* CachedTriggerEventData = nullptr;

		float ChargeStartTime = 0.f;
		float HeldTime = 0.f;

	public:
		virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

		UFUNCTION()
		virtual void OnConfirmAction(FGameplayEventData Payload);
		
		UFUNCTION()
		virtual void OnCancelAction(FGameplayEventData Payload);
};
