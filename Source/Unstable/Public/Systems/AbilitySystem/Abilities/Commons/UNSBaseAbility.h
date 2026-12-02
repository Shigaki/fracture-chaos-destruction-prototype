// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "UNSBaseAbility.generated.h"

/**
 * 
 */
UCLASS()
class UNSTABLE_API UUNSBaseAbility : public UGameplayAbility
{
	GENERATED_BODY()

	protected:		
		UPROPERTY(EditDefaultsOnly, Category = "GAS|Cooldown")
		FScalableFloat CooldownDuration;

		UPROPERTY(EditDefaultsOnly, Category = "GAS|Cooldown")
		FGameplayTag CooldownTag;

		virtual const FGameplayTagContainer* GetCooldownTags() const override;

		virtual void ApplyCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const override;

		UPROPERTY(EditDefaultsOnly, Category="UI")
		FGameplayTag UIEvent_AbilityStarted;

		UPROPERTY(EditDefaultsOnly, Category="UI")
		FGameplayTag UIEvent_AbilityEnded;
		
	public:
		UUNSBaseAbility();

		/**
		 * Override the base class's ActivateAbility function to define the behavior of our ability.
		 * This function verifies the validity of the actors and executes the ability.
		 *
		 * This function commits the ability, then EndAbility must be manually called on the child class.
		 * If the ability cannot be performed (e.g., due to lack of resources), the function
		 * drops the execution. This is a boilerplate function that should be overridden in
		 * the child class to define the specific behavior of the ability.
		 *
		 * @param Handle The handle to the ability spec
		 * @param ActorInfo The actor info of the gameplay ability
		 * @param ActivationInfo The activation info for the ability
		 * @param TriggerEventData The trigger event data for the ability
		 */
		virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

		virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
		
		void Notify_AbilityStarted(FGameplayTag EventTag);
		void Notify_AbilityEnded(FGameplayTag EventTag);

	protected:
		// ───── Montage helpers ─────

		// Optional default montage for the ability. Subclasses decide when to play it
		// (typically via PlayAbilityMontage(AbilityMontage) in ActivateAbility) and how
		// to react to completion via the OnMontage* virtuals. Abilities that drive
		// montages per-step (e.g. combos) can leave this null.
		UPROPERTY(EditDefaultsOnly, Category = "Ability|Montage")
		TObjectPtr<UAnimMontage> AbilityMontage;

		// Plays a montage and binds completion/interrupt callbacks.
		// OnCompleted fires when montage reaches the end naturally.
		// OnInterrupted fires when montage is cancelled externally.
		// Both internally call the protected virtuals below.
		UFUNCTION(BlueprintCallable, Category = "Ability|Montage")
		void PlayAbilityMontage(
			UAnimMontage* Montage,
			float PlayRate = 1.0f,
			FName StartSection = NAME_None);

		// Stop currently playing ability montage
		UFUNCTION(BlueprintCallable, Category = "Ability|Montage")
		void StopAbilityMontage();

		// Override in subclasses to react to montage events
		virtual void OnMontageCompleted() {}
		virtual void OnMontageInterrupted() {}
		virtual void OnMontageCancelled() {}
		
	private:
		float GlobalCooldownDuration;

		// Bound task callbacks — routed to virtual functions
		UFUNCTION()
		void HandleMontageCompleted();
		UFUNCTION()
		void HandleMontageInterrupted();
		UFUNCTION()
		void HandleMontageCancelled();
		UFUNCTION()
		void HandleMontageBlendOut();    // fires just before completion

		// Active montage task — kept so we can cancel it
		UPROPERTY()
		TObjectPtr<class UAbilityTask_PlayMontageAndWait> ActiveMontageTask;
};
