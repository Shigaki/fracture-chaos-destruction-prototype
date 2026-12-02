// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Commons/UNSBaseAbility.h"
#include "UNSHitReactAbility.generated.h"

UCLASS()
class UNSTABLE_API UUNSHitReactAbility : public UUNSBaseAbility
{
	GENERATED_BODY()

public:
	UUNSHitReactAbility();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

	virtual void OnMontageCompleted() override;
	virtual void OnMontageInterrupted() override;
	virtual void OnMontageCancelled() override;

	UPROPERTY(EditDefaultsOnly, Category="HitReact")
	TObjectPtr<UAnimMontage> LightHitMontage;

	UPROPERTY(EditDefaultsOnly, Category="HitReact")
	TObjectPtr<UAnimMontage> HeavyHitMontage;

	UPROPERTY(EditDefaultsOnly, Category="HitReact")
	TSubclassOf<UGameplayEffect> StaggerEffect;

private:
	FGameplayAbilitySpecHandle CachedHandle;
	const FGameplayAbilityActorInfo* CachedActorInfo = nullptr;
	FGameplayAbilityActivationInfo CachedActivationInfo;

	bool bIsHeavyHit = false;
};
