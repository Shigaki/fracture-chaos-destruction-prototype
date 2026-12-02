// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Commons/UNSBaseAbility.h"
#include "UNSLightAttackAbility.generated.h"


struct FNSAttackStep;
class UNSMeleeHitDetector;
class UNSComboSequenceData;

// LMB tap — multi-step light combo (3-4 hits, per-weapon UNSComboSequenceData). Activated via
// Event.Attack.TriggerLight (sent by UUNSAttackChainAbility's Family=Light instance on a quick tap).
UCLASS()
class UNSTABLE_API UUNSLightAttackAbility : public UUNSBaseAbility
{
	GENERATED_BODY()

	public:
		UUNSLightAttackAbility();

		// Combo steps — assign DA_WarriorLightAttack etc. in editor
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
		TObjectPtr<UNSComboSequenceData> LightAttackData;

		// When true, passes the avatar's forward vector to RouteHit as the chaos impulse direction
		// instead of computing it from the relative position between instigator and hit actor.
		// Toggle to compare which feels better for destructible impacts.
		UPROPERTY(EditDefaultsOnly, Category = "Hit")
		bool bUseAimDirectionForImpact = true;

		// Distance from the avatar's location to the projectile spawn point
		UPROPERTY(EditDefaultsOnly, Category = "Projectile")
		float SpawnOffset = 80.0f;

	protected:
		virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
		virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

		// Routed from base
		virtual void OnMontageCompleted() override;
		virtual void OnMontageInterrupted() override;
		virtual void OnMontageCancelled() override;

		// Override in subclasses to change step behavior.
		// Default: melee swing. Mage override: spawn projectile.
		// WindowDuration is the Hit Window anim notify's duration, passed via the gameplay event payload.
		virtual void ExecuteStepAction(const FNSAttackStep& Step, int32 StepIndex, float WindowDuration);

		// Override in subclasses to change window-close behavior
		// Default: end swing. Projectile override: do nothing.
		virtual void OnStepActionWindowClosed();

		FGameplayAbilitySpecHandle CachedHandle;
		const FGameplayAbilityActorInfo* CachedActorInfo = nullptr;
		FGameplayAbilityActivationInfo CachedActivationInfo;

		UPROPERTY(EditDefaultsOnly, Category="Movement")
		TSubclassOf<UGameplayEffect> AttackingMovementEffect;

		// How long before the recovery animation fully finishes that Dash becomes usable again
		// (clears State.Attacking early instead of waiting for OnMontageCompleted).
		UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "0.0"))
		float DashCancelLeadTime = 0.15f;

	private:
		void ExecuteComboStep(int32 StepIndex);
		void ResetCombo();
		void SpawnProjectileAtIndex(const FNSAttackStep& Step, int32 ProjectileIndex, FVector BaseDirection);

		UFUNCTION()
		void OnHitDetected(AActor* HitActor, FHitResult HitResult);

		UFUNCTION()
		void OnHitWindowBegin(FGameplayEventData Payload);

		UFUNCTION()
		void OnHitWindowEnd(FGameplayEventData Payload);

		// Fires on every Event.Attack.TriggerLight received while this ability is already active —
		// replaces GAS's input-tag "already active" dispatch, since this ability is no longer bound
		// to Input.Attack directly (that would let it activate outside the chain arbiter).
		UFUNCTION()
		void OnChainInputReceived(FGameplayEventData Payload);

		// Fires on Event.Attack.Escalate while this ability is active â a hold past the chain
		// ability's threshold. Tears down the in-flight step cleanly and hands off to Charged/Special.
		UFUNCTION()
		void OnEscalationRequested(FGameplayEventData Payload);

		void CancelHitWindowTasks();

		// Removes State.Attacking and the movement-slow effect. Called as soon as the current
		// step's recovery animation finishes (rather than waiting out the full combo-reset
		// buffer) so the player isn't slowed after the attack has visibly ended.
		void ClearAttackingState();

		// Fires on DashCancelTimer (DashCancelLeadTime before the montage's natural end). Frees
		// movement/dash the same as ClearAttackingState, and additionally force-stops the montage
		// so the mesh actually blends out of the recovery pose instead of visually holding it
		// until the animation finishes on its own — closes the gap between "mechanically free to
		// move" and "still looks locked in the swing." Purely cosmetic — must NOT affect combo
		// window/resolution timing, see FinishStep/StepEndTimer. Interim fix pending a proper
		// AnimBP-driven movement blend; safe to delete once that lands, nothing else depends on it.
		void HandleRecoveryCancel();

		// Resolves the current step: honors a buffered input by advancing the combo, otherwise
		// resets with no further delay. Always fires at the step's true natural montage length via
		// StepEndTimer — deliberately independent of HandleRecoveryCancel's early cosmetic stop, so
		// cutting the recovery pose short for movement/visual reasons never shrinks the actual
		// input window the player gets to continue the combo.
		void FinishStep();

		FActiveGameplayEffectHandle AttackingMovementEffectHandle;

		int32 CurrentStep = 0;
		bool bInputBuffered = false;
		bool bInComboInputWindow = false;
		bool bComboActive = false;

		// Guards FinishStep against running twice for the same step (StepEndTimer is the normal
		// path; OnMontageCompleted is a safety net in case the montage naturally completes before
		// StepEndTimer fires, e.g. DashCancelLeadTime tuned to 0).
		bool bStepFinished = false;

		// Set just before HandleRecoveryCancel force-stops the montage, so whichever callback the
		// engine routes an ExternalCancel through (Cancelled or Interrupted — not fully pinned
		// down without engine source on hand) is swallowed as a no-op rather than treated as a
		// genuine external interruption (e.g. getting hit mid-swing, which should hard-reset).
		bool bEndingRecoveryEarly = false;

		FTimerHandle ComboInputWindowTimer;
		FTimerHandle ComboAdvanceTimer;
		FTimerHandle StepEndTimer;
		FTimerHandle DashCancelTimer;

		UPROPERTY()
		TObjectPtr<class UAbilityTask_WaitGameplayEvent> HitWindowBeginTask;

		UPROPERTY()
		TObjectPtr<class UAbilityTask_WaitGameplayEvent> HitWindowEndTask;

		UPROPERTY()
		TObjectPtr<class UAbilityTask_WaitGameplayEvent> ChainInputTask;

		UPROPERTY()
		TObjectPtr<class UAbilityTask_WaitGameplayEvent> EscalationTask;

		UPROPERTY()
		TObjectPtr<UNSMeleeHitDetector> HitDetector;

		// Active timers for multi-projectile burst spawning — cleared in EndAbility
		TArray<FTimerHandle> ProjectileSpawnTimers;
};
