// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Systems/AbilitySystem/Abilities/Enemy/UNSEnemyAbility.h"
#include "UNSEnemyMeleeAbility.generated.h"

class UNSEnemyAttackData;
class UNSMeleeHitDetector;

// Auto-progressing melee combo for enemies — no input buffering.
// Reuses UNSEnemyAttackData so the same DA_GoblinMelee asset drives both hit windows and swing params.
// Steps execute sequentially; the next slash begins as soon as the montage for the previous ends.
UCLASS()
class UNSTABLE_API UUNSEnemyMeleeAbility : public UUNSEnemyAbility
{
	GENERATED_BODY()

public:
	UUNSEnemyMeleeAbility();

	// Assign a UNSEnemyAttackData asset in Blueprint defaults
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy|Melee")
	TObjectPtr<UNSEnemyAttackData> AttackData;

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	virtual void OnMontageCompleted() override;
	virtual void OnMontageInterrupted() override;

private:
	void ExecuteSlash(int32 SlashIndex);

	UFUNCTION()
	void OnHitDetected(AActor* HitActor, FHitResult HitResult);

	int32 CurrentSlash = 0;

	FTimerHandle HitWindowOpenTimer;
	FTimerHandle HitWindowCloseTimer;

	FGameplayAbilitySpecHandle CachedHandle;
	const FGameplayAbilityActorInfo* CachedActorInfo = nullptr;
	FGameplayAbilityActivationInfo CachedActivationInfo;

	UPROPERTY()
	TObjectPtr<UNSMeleeHitDetector> HitDetector;
};
