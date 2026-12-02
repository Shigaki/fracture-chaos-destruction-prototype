// Fill out your copyright notice in the Description page of Project Settings.

#include "Systems/AbilitySystem/Abilities/UNSChargedAttackAbility.h"

#include "AbilitySystemComponent.h"
#include "UNSGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "GameFramework/Character.h"
#include "Helpers/UNSCombatLibrary.h"
#include "Systems/AbilitySystem/Effects/UNSChargingMovementEffect.h"
#include "Systems/AbilitySystem/Effects/UNSManaCostEffect.h"
#include "Systems/AbilitySystem/UNSAbilitySystemComponent.h"
#include "Systems/AbilitySystem/UNSAttributeSet.h"
#include "Systems/Combat/UNSMeleeHitDetector.h"

UUNSChargedAttackAbility::UUNSChargedAttackAbility()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(UNSGameplayTags::Ability_ChargedAttack);
	SetAssetTags(Tags);

	ActivationOwnedTags.AddTag(UNSGameplayTags::State_Charging);
	ActivationBlockedTags.AddTag(UNSGameplayTags::State_HoldingItem);
	ActivationBlockedTags.AddTag(UNSGameplayTags::State_Dashing);
	ActivationBlockedTags.AddTag(UNSGameplayTags::Cooldown_Attack_Charged);

	CooldownTag = UNSGameplayTags::Cooldown_Attack_Charged;
	CooldownDuration = 1.5f;

	// Light-configured defaults out of the box — the Heavy-configured Blueprint instance
	// overrides Family, AssetTags (Ability.ChargedHeavyAttack), CancelAbilitiesWithTag
	// (Ability.ChargedAttack), CooldownTag (Cooldown.Attack.HeavyCharged), and the AbilityTriggers
	// entry below (Event.Attack.TriggerHeavyCharged) in its Class Defaults.
	CancelAbilitiesWithTag.AddTag(UNSGameplayTags::Ability_ChargedHeavyAttack);

	FAbilityTriggerData ChargeTrigger;
	ChargeTrigger.TriggerTag = UNSGameplayTags::Event_Attack_TriggerCharged;
	ChargeTrigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(ChargeTrigger);

	ChargingMovementEffect = UUNSChargingMovementEffect::StaticClass();
	ManaCostEffect = UUNSManaCostEffect::StaticClass();
}

void UUNSChargedAttackAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
		IsValid(ASC) && IsValid(ChargingMovementEffect))
	{
		const FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
		const FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(ChargingMovementEffect, 1.f, Context);
		ChargingMovementEffectHandle = ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}

	if (IsValid(ChargeMontage))
	{
		bChargeMontagePlaying = true;
		PlayAbilityMontage(ChargeMontage);
	}

	if (bAutoReleaseOnFullCharge)
	{
		const float TimeUntilMaxCharge = FMath::Max(MaxChargeTime - (GetWorld()->GetTimeSeconds() - ChargeStartTime), 0.f);
		AutoReleaseTask = UAbilityTask_WaitDelay::WaitDelay(this, TimeUntilMaxCharge);
		AutoReleaseTask->OnFinish.AddDynamic(this, &UUNSChargedAttackAbility::OnAutoReleaseTimerExpired);
		AutoReleaseTask->ReadyForActivation();
	}
}

void UUNSChargedAttackAbility::OnAutoReleaseTimerExpired()
{
	AutoReleaseTask = nullptr;
	OnConfirmAction(FGameplayEventData());
}

void UUNSChargedAttackAbility::OnConfirmAction(FGameplayEventData Payload)
{
	Super::OnConfirmAction(Payload); // calculates HeldTime

	// A manual release (or this auto-release call itself) resolves the charge — any still-pending
	// auto-release timer must not double-fire OnConfirmAction later.
	if (AutoReleaseTask)
	{
		AutoReleaseTask->EndTask();
		AutoReleaseTask = nullptr;
	}

	// Past the charging phase now — a subsequent montage naturally completing (windup-cancel or
	// the landed swing) should end the ability as normal, not be treated as an early charge loop.
	bChargeMontagePlaying = false;

	if (!CommitAbility(CachedHandle, CachedActorInfo, CachedActivationInfo))
	{
		EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, true);
		return;
	}

	UUNSAbilitySystemComponent* ASC = Cast<UUNSAbilitySystemComponent>(
		CachedActorInfo ? CachedActorInfo->AbilitySystemComponent.Get() : nullptr);

	const UUNSAttributeSet* Attribs = ASC ? ASC->GetSet<UUNSAttributeSet>() : nullptr;
	const bool bInsufficientMana = !IsValid(Attribs) || Attribs->GetMana() < ManaCost;

	if (HeldTime < MinimumHoldToLand || bInsufficientMana)
	{
		// Whiffed — either held too briefly to land a hit, or not enough Mana to actually land the
		// Special. Charging still plays out in full either way; just the cancel/windup cosmetic (if any).
		if (IsValid(ASC))
		{
			ASC->NotifyAttackResolved(EUNSAttackChainState::Open, 0.f);
		}

		if (IsValid(WindupCancelMontage))
		{
			PlayAbilityMontage(WindupCancelMontage);
		}
		else
		{
			EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
		}
		return;
	}

	if (IsValid(ASC) && IsValid(ManaCostEffect))
	{
		const FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
		const FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(ManaCostEffect, 1.f, Context);
		Spec.Data->SetSetByCallerMagnitude(UNSGameplayTags::Data_ManaCost, -ManaCost);
		ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}

	const float Alpha = FMath::GetMappedRangeValueClamped(
		FVector2D(MinimumHoldToLand, MaxChargeTime), FVector2D(0.f, 1.f), HeldTime);

	ScaledStep = BaseStep;
	ScaledStep.ImpactForce *= FMath::Lerp(1.f, MaxDamageMultiplier, Alpha);
	ScaledStep.SwingRadius *= FMath::Lerp(1.f, MaxRangeMultiplier, Alpha);

	if (const ACharacter* Char = Cast<ACharacter>(CachedActorInfo->AvatarActor.Get()))
	{
		HitDetector = Char->FindComponentByClass<UNSMeleeHitDetector>();
		if (IsValid(HitDetector))
		{
			HitDetector->OnMeleeHit.AddDynamic(this, &UUNSChargedAttackAbility::OnHitDetected);
		}
	}

	PlayAbilityMontage(ScaledStep.AttackMontage);

	HitWindowBeginTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, UNSGameplayTags::Event_Ability_HitWindow_Begin, nullptr, false, true);
	HitWindowBeginTask->EventReceived.AddDynamic(this, &UUNSChargedAttackAbility::OnHitWindowBegin);
	HitWindowBeginTask->ReadyForActivation();

	HitWindowEndTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, UNSGameplayTags::Event_Ability_HitWindow_End, nullptr, false, true);
	HitWindowEndTask->ReadyForActivation();

	if (IsValid(ASC))
	{
		const bool bIsHeavyTier = Family == EUNSAttackFamily::Heavy;
		const EUNSAttackChainState NextState = bIsHeavyTier ? EUNSAttackChainState::Closed : EUNSAttackChainState::RequireHeavy;
		const float Window = bIsHeavyTier
			? 0.f
			: (IsValid(ScaledStep.AttackMontage) ? ScaledStep.AttackMontage->GetPlayLength() + 0.5f : 0.5f);
		ASC->NotifyAttackResolved(NextState, Window);
	}
}

void UUNSChargedAttackAbility::OnHitWindowBegin(FGameplayEventData Payload)
{
	if (!IsValid(HitDetector))
	{
		return;
	}

	const FVector Direction = GetAvatarActorFromActorInfo()->GetActorForwardVector();
	HitDetector->PerformInstantSwing(Direction, ScaledStep.SwingArcDegrees, ScaledStep.SwingRadius, ScaledStep.ImpactForce, ScaledStep.ActiveHitTags);
}

void UUNSChargedAttackAbility::OnHitDetected(AActor* HitActor, FHitResult HitResult)
{
	if (!IsValid(HitActor))
	{
		return;
	}

	UUNSCombatLibrary::RouteHit(
		HitActor,
		HitResult,
		ScaledStep.ImpactForce,
		GetAvatarActorFromActorInfo(),
		ScaledStep.DamageEffect,
		GetAbilitySystemComponentFromActorInfo(),
		GetAvatarActorFromActorInfo()->GetActorForwardVector()
	);
}

void UUNSChargedAttackAbility::OnCancelAction(FGameplayEventData Payload)
{
	if (AutoReleaseTask)
	{
		AutoReleaseTask->EndTask();
		AutoReleaseTask = nullptr;
	}

	bChargeMontagePlaying = false;

	if (UUNSAbilitySystemComponent* ASC = Cast<UUNSAbilitySystemComponent>(
		CachedActorInfo ? CachedActorInfo->AbilitySystemComponent.Get() : nullptr))
	{
		ASC->NotifyAttackResolved(EUNSAttackChainState::Open, 0.f);
	}

	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, true);
}

void UUNSChargedAttackAbility::OnMontageCompleted()
{
	if (bChargeMontagePlaying)
	{
		// ChargeMontage reached its own natural end while still held — it isn't authored as a
		// seamless loop (or the loop section isn't set up), but the player hasn't released yet,
		// so just replay it instead of tearing the whole ability down mid-charge.
		if (IsValid(ChargeMontage))
		{
			PlayAbilityMontage(ChargeMontage);
		}
		return;
	}

	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
}

void UUNSChargedAttackAbility::OnMontageInterrupted()
{
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, true);
}

void UUNSChargedAttackAbility::EndAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	if (HitWindowBeginTask)
	{
		HitWindowBeginTask->EndTask();
		HitWindowBeginTask = nullptr;
	}
	if (HitWindowEndTask)
	{
		HitWindowEndTask->EndTask();
		HitWindowEndTask = nullptr;
	}
	if (AutoReleaseTask)
	{
		AutoReleaseTask->EndTask();
		AutoReleaseTask = nullptr;
	}
	if (IsValid(HitDetector))
	{
		HitDetector->OnMeleeHit.RemoveDynamic(this, &UUNSChargedAttackAbility::OnHitDetected);
	}

	if (ChargingMovementEffectHandle.IsValid())
	{
		if (UAbilitySystemComponent* ASC = ActorInfo ? ActorInfo->AbilitySystemComponent.Get() : nullptr)
		{
			ASC->RemoveActiveGameplayEffect(ChargingMovementEffectHandle);
		}
		ChargingMovementEffectHandle = FActiveGameplayEffectHandle();
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
