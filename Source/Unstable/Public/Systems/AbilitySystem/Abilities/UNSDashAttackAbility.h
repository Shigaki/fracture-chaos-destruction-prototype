// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Systems/AbilitySystem/Abilities/Commons/UNSBaseAbility.h"
#include "Systems/Combat/UNSAttackData.h"
#include "UNSDashAttackAbility.generated.h"

class UNSMeleeHitDetector;
class UAbilityTask_WaitGameplayEvent;

UCLASS()
class UNSTABLE_API UUNSDashAttackAbility : public UUNSBaseAbility
{
	GENERATED_BODY()

public:
	UUNSDashAttackAbility();

	// Defines the swing shape, damage, and montage for the dash attack hit
	UPROPERTY(EditDefaultsOnly, Category = "Dash Attack")
	FNSAttackStep AttackStep;

protected:
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

	virtual void OnMontageCompleted() override;
	virtual void OnMontageInterrupted() override;

private:
	UFUNCTION()
	void OnHitWindowBegin(FGameplayEventData Payload);

	UFUNCTION()
	void OnHitDetected(AActor* HitActor, FHitResult HitResult);

	FGameplayAbilitySpecHandle CachedHandle;
	const FGameplayAbilityActorInfo* CachedActorInfo = nullptr;
	FGameplayAbilityActivationInfo CachedActivationInfo;

	UPROPERTY()
	TObjectPtr<UNSMeleeHitDetector> HitDetector;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitGameplayEvent> HitWindowBeginTask;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitGameplayEvent> HitWindowEndTask;
};
