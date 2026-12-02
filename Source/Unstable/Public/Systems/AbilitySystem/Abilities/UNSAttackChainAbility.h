// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Systems/AbilitySystem/Abilities/Commons/UNSBaseAbility.h"
#include "UNSAttackChainAbility.generated.h"

class UAbilityTask_WaitDelay;
class UAbilityTask_WaitGameplayEvent;

UENUM(BlueprintType)
enum class EUNSAttackFamily : uint8
{
	Light,
	Heavy
};

// Sole ability bound to Input.Attack (Family=Light) / Input.HeavyAttack (Family=Heavy).
// Fires the tap attack IMMEDIATELY on press (no arbiter delay), then watches whether the press is
// still held past HoldToEscalateThreshold — if so, asks UUNSAbilitySystemComponent to escalate the
// in-flight attack into the Charged/Special ability. Does not execute attacks itself — it's a pure
// router/watchdog and ends once the escalation decision is made (or the button is released).
UCLASS()
class UNSTABLE_API UUNSAttackChainAbility : public UUNSBaseAbility
{
	GENERATED_BODY()

public:
	UUNSAttackChainAbility();

	UPROPERTY(EditDefaultsOnly, Category = "Attack Chain")
	EUNSAttackFamily Family = EUNSAttackFamily::Light;

	// How long a press must be held past the instant-fired attack before it escalates into the
	// Charged/Special ability instead of just letting the tap attack play out normally.
	UPROPERTY(EditDefaultsOnly, Category = "Attack Chain", meta = (ClampMin = "0.0"))
	float HoldToEscalateThreshold = 0.2f;

protected:
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

private:
	UFUNCTION()
	void OnReleased(FGameplayEventData Payload);

	UFUNCTION()
	void OnEscalate();

	void StopWatching();

	FGameplayAbilitySpecHandle CachedHandle;
	const FGameplayAbilityActorInfo* CachedActorInfo = nullptr;
	FGameplayAbilityActivationInfo CachedActivationInfo;

	float PressTime = 0.f;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> HoldTask;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitGameplayEvent> ReleaseTask;

	bool bResolved = false;
};
