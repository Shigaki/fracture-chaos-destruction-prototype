// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Systems/AbilitySystem/Abilities/Commons/UNSBaseAbility.h"
#include "Systems/Combat/UNSAttackData.h"
#include "UNSHeavyAttackAbility.generated.h"

class UNSMeleeHitDetector;
class UAbilityTask_WaitGameplayEvent;

// RMB tap — a single decisive Heavy hit, no combo chain. Activated via Event.Attack.TriggerHeavy
// (sent by UUNSAttackChainAbility's Family=Heavy instance on a quick tap).
UCLASS()
class UNSTABLE_API UUNSHeavyAttackAbility : public UUNSBaseAbility
{
	GENERATED_BODY()

public:
	UUNSHeavyAttackAbility();

	// Defines the swing shape, damage, and montage for the heavy hit
	UPROPERTY(EditDefaultsOnly, Category = "Heavy Attack")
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

	// Fires on Event.Attack.Escalate while this ability is active — a hold past the chain ability's
	// threshold. Stops the swing cleanly and ends; UUNSAbilitySystemComponent::RequestAttackEscalation
	// triggers the matching Charged/Special ability right after.
	UFUNCTION()
	void OnEscalationRequested(FGameplayEventData Payload);

	FGameplayAbilitySpecHandle CachedHandle;
	const FGameplayAbilityActorInfo* CachedActorInfo = nullptr;
	FGameplayAbilityActivationInfo CachedActivationInfo;

	UPROPERTY()
	TObjectPtr<UNSMeleeHitDetector> HitDetector;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitGameplayEvent> HitWindowBeginTask;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitGameplayEvent> HitWindowEndTask;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitGameplayEvent> EscalationTask;
};
