// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Systems/AbilitySystem/Abilities/Commons/UNSChargedAbility.h"
#include "Systems/AbilitySystem/Abilities/UNSAttackChainAbility.h"
#include "Systems/Combat/UNSAttackData.h"
#include "UNSChargedAttackAbility.generated.h"

class UNSMeleeHitDetector;
class UAbilityTask_WaitGameplayEvent;
class UAbilityTask_WaitDelay;

// Handles both Charged Light (LMB hold) and Charged Heavy (RMB hold) — same timing/scaling
// shape, just different power budgets and tags. Two Blueprint-configured instances are granted
// (Family=Light / Family=Heavy); see UNSPlayerCharacter DefaultAbilities editor wiring.
UCLASS()
class UNSTABLE_API UUNSChargedAttackAbility : public UUNSChargedAbility
{
	GENERATED_BODY()

public:
	UUNSChargedAttackAbility();

	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack")
	EUNSAttackFamily Family = EUNSAttackFamily::Light;

	// Plays the moment the button is pressed and loops (via a looping section on the montage
	// itself) for as long as the player holds — the windup/charging pose. Swapped out for
	// BaseStep.AttackMontage (on land) or WindupCancelMontage (on whiff) the instant the button
	// is released; see PlayAbilityMontage's cancel-and-replace behavior in UUNSBaseAbility.
	// If this doesn't loop cleanly (no loop section authored) and reaches its own natural end
	// while still held, it's simply replayed rather than ending the ability out from under an
	// in-progress charge — see the bChargeMontagePlaying guard in OnMontageCompleted.
	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack")
	TObjectPtr<UAnimMontage> ChargeMontage;

	// Applied on press, removed the moment the charge resolves (landed/whiffed/cancelled) —
	// roots the avatar in place while charging. Defaults to UUNSChargingMovementEffect (full
	// root); assign a partial-slow effect instead if a weapon should allow strafing while charging.
	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack")
	TSubclassOf<UGameplayEffect> ChargingMovementEffect;

	// Montage/damage/swing shape for the landed hit. Range/damage are scaled at runtime by how
	// long the button was held (see MinimumHoldToLand / MaxChargeTime / MaxDamageMultiplier / MaxRangeMultiplier).
	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack")
	FNSAttackStep BaseStep;

	// Releasing before this hold time whiffs — no hit, just the cancel/windup cosmetic.
	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack", meta = (ClampMin = "0.0"))
	float MinimumHoldToLand = 0.5f;

	// Holding past this caps the scaling — further holding doesn't add more power.
	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack", meta = (ClampMin = "0.0"))
	float MaxChargeTime = 1.0f;

	// Damage/impact multiplier at MinimumHoldToLand is always 1.0; this is the multiplier at MaxChargeTime.
	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack", meta = (ClampMin = "1.0"))
	float MaxDamageMultiplier = 1.5f;

	// Swing radius multiplier at MinimumHoldToLand is always 1.0; this is the multiplier at MaxChargeTime.
	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack", meta = (ClampMin = "1.0"))
	float MaxRangeMultiplier = 1.2f;

	// Optional short cosmetic played when the player releases before MinimumHoldToLand (whiffed windup).
	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack")
	TObjectPtr<UAnimMontage> WindupCancelMontage;

	// Mana spent when the Special actually lands (not on whiff). Charging still plays out in full
	// even with insufficient Mana — it just whiffs at release, same as holding too briefly.
	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack", meta = (ClampMin = "0.0"))
	float ManaCost = 25.f;

	// Instant GE applying -ManaCost to Mana (via SetByCaller) on a landed hit. Defaults to
	// UUNSManaCostEffect; one class instance can serve every Special since cost is passed at apply time.
	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack")
	TSubclassOf<UGameplayEffect> ManaCostEffect;

	// If true, reaching MaxChargeTime while still held fires the Special automatically instead of
	// waiting for the player to release. If false (default), the player must always release manually.
	UPROPERTY(EditDefaultsOnly, Category = "Charged Attack")
	bool bAutoReleaseOnFullCharge = false;

protected:
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void OnConfirmAction(FGameplayEventData Payload) override;
	virtual void OnCancelAction(FGameplayEventData Payload) override;
	virtual void OnMontageCompleted() override;
	virtual void OnMontageInterrupted() override;

	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

private:
	UFUNCTION()
	void OnHitWindowBegin(FGameplayEventData Payload);

	UFUNCTION()
	void OnHitDetected(AActor* HitActor, FHitResult HitResult);

	UFUNCTION()
	void OnAutoReleaseTimerExpired();

	// Scaled copy of BaseStep for the hit that's about to land, computed once in OnConfirmAction.
	FNSAttackStep ScaledStep;

	// True from ActivateAbility until OnConfirmAction/OnCancelAction fires — guards
	// OnMontageCompleted against tearing the ability down if ChargeMontage reaches its own
	// natural end while the player is still holding the button.
	bool bChargeMontagePlaying = false;

	FActiveGameplayEffectHandle ChargingMovementEffectHandle;

	UPROPERTY()
	TObjectPtr<UNSMeleeHitDetector> HitDetector;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitGameplayEvent> HitWindowBeginTask;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitGameplayEvent> HitWindowEndTask;

	// Only active when bAutoReleaseOnFullCharge is true — fires the Special automatically once
	// MaxChargeTime is reached without a manual release.
	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> AutoReleaseTask;
};
