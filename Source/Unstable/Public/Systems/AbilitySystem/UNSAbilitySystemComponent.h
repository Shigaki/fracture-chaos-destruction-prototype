// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "Engine/EngineTypes.h"
#include "UNSAbilitySystemComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityActivated, const FGameplayEventData&, Payload);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityDeactivated, const FGameplayEventData&, Payload);

enum class EUNSAttackFamily : uint8;

// Tracks what the next Input.Attack / Input.HeavyAttack press is allowed to do.
// Open: any attack family may fire. RequireHeavy: only the Heavy family (tap or hold) may fire —
// set after a Charged Light hit lands. Closed: nothing may fire except Dash — set after a Heavy hit lands.
UENUM(BlueprintType)
enum class EUNSAttackChainState : uint8
{
	Open,
	RequireHeavy,
	Closed
};

/**
 *
 */
UCLASS()
class UNSTABLE_API UUNSAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

	public:
		void AbilityInputTagPressed(FGameplayTag InputTag);
		void AbilityInputTagReleased(FGameplayTag InputTag);

		virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;

		void HandleAbilityActivated(const FGameplayEventData& Payload) const;
		void HandleAbilityDeactivated(const FGameplayEventData& Payload) const;

		// Called by an attack ability once it actually commits to an attack (not on mere input press).
		// NextState governs what the *next* Input.Attack/Input.HeavyAttack press is allowed to do.
		// ChainWindowDuration <= 0 means no follow-up window is opened (state persists until the
		// ability's own recovery timing calls this again, or a full reset elsewhere returns it to Open).
		void NotifyAttackResolved(EUNSAttackChainState NextState, float ChainWindowDuration);

		EUNSAttackChainState GetAttackChainState() const { return ChainState; }

		// Called by UUNSAttackChainAbility when a press is held past the escalate threshold. Tears
		// down whatever Light/Heavy attack step is in-flight (Event.Attack.Escalate) and immediately
		// triggers the matching Charged/Special ability, carrying ElapsedHold into its charge-time math.
		void RequestAttackEscalation(EUNSAttackFamily Family, float ElapsedHold);

	protected:
		TMap<FGameplayTag, TArray<FGameplayAbilitySpecHandle>> InputBoundAbilities;

		UPROPERTY(BlueprintAssignable)
		FOnAbilityActivated OnAbilityActivated;

		UPROPERTY(BlueprintAssignable)
		FOnAbilityDeactivated OnAbilityDeactivated;

	private:
		EUNSAttackChainState ChainState = EUNSAttackChainState::Open;
		FTimerHandle ChainWindowTimer;
};
