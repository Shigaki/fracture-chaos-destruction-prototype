// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Systems/AbilitySystem/Abilities/Enemy/UNSEnemyAbility.h"
#include "UNSEnemyChargeAbility.generated.h"

// Charge/pierce ability: enemy locks onto target direction, winds up, then dashes forward.
// Deals damage to any pawn overlapped during the charge.
// Assign as SecondaryAbilityClass on BP_GoblinEnemy and set bHasSecondaryAbility = true.
UCLASS()
class UNSTABLE_API UUNSEnemyChargeAbility : public UUNSEnemyAbility
{
	GENERATED_BODY()

public:
	UUNSEnemyChargeAbility();

	// Launch speed during the charge phase
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy|Charge")
	float ChargeSpeed = 1800.f;

	// How long the character is in the air after launch before the ability ends
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy|Charge")
	float ChargeDuration = 0.45f;

	// Sphere radius for overlap detection during the charge (centered on the enemy)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy|Charge")
	float ChargeHitRadius = 60.f;

	// Physics impulse applied to targets hit
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy|Charge")
	float ChargeImpactForce = 900000.f;

	// Seconds between ActivateAbility and LaunchCharacter — plays wind-up animation
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy|Charge")
	float WindUpTime = 0.3f;

	// Animation to play covering wind-up + charge — assign in Blueprint defaults
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy|Charge")
	TObjectPtr<UAnimMontage> ChargeMontage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy|Combat")
	TSubclassOf<UGameplayEffect> DamageEffectClass;

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

private:
	void BeginCharge();
	void EndCharge();
	void TickChargeHit();

	FTimerHandle WindUpTimer;
	FTimerHandle ChargeDurationTimer;
	FTimerHandle HitCheckTimer;

	// Locked at ability start — prevents steering mid-wind-up
	FVector ChargeDirection = FVector::ZeroVector;
	TSet<TWeakObjectPtr<AActor>> HitActorsDuringCharge;

	FGameplayAbilitySpecHandle CachedHandle;
	const FGameplayAbilityActorInfo* CachedActorInfo = nullptr;
	FGameplayAbilityActivationInfo CachedActivationInfo;
};
