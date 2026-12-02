// Fill out your copyright notice in the Description page of Project Settings.

#include "Systems/AbilitySystem/Abilities/UNSHeavyAttackAbility.h"

#include "UNSGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "GameFramework/Character.h"
#include "Helpers/UNSCombatLibrary.h"
#include "Systems/AbilitySystem/UNSAbilitySystemComponent.h"
#include "Systems/Combat/UNSMeleeHitDetector.h"

UUNSHeavyAttackAbility::UUNSHeavyAttackAbility()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(UNSGameplayTags::Ability_Heavy);
	SetAssetTags(Tags);

	ActivationBlockedTags.AddTag(UNSGameplayTags::State_HoldingItem);
	ActivationBlockedTags.AddTag(UNSGameplayTags::State_Dashing);
	ActivationBlockedTags.AddTag(UNSGameplayTags::State_HitReact);
	ActivationBlockedTags.AddTag(UNSGameplayTags::State_Staggered);
	ActivationBlockedTags.AddTag(UNSGameplayTags::Cooldown_Attack_Heavy);

	// A plain RMB tap interrupts an in-progress LMB charge and lands the Heavy hit instead.
	CancelAbilitiesWithTag.AddTag(UNSGameplayTags::Ability_ChargedAttack);

	CooldownTag = UNSGameplayTags::Cooldown_Attack_Heavy;
	CooldownDuration = 0.5f;

	FAbilityTriggerData HeavyTrigger;
	HeavyTrigger.TriggerTag = UNSGameplayTags::Event_Attack_TriggerHeavy;
	HeavyTrigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(HeavyTrigger);
}

void UUNSHeavyAttackAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	CachedHandle = Handle;
	CachedActorInfo = ActorInfo;
	CachedActivationInfo = ActivationInfo;

	if (const ACharacter* Char = Cast<ACharacter>(ActorInfo->AvatarActor.Get()))
	{
		HitDetector = Char->FindComponentByClass<UNSMeleeHitDetector>();
		if (IsValid(HitDetector))
		{
			HitDetector->OnMeleeHit.AddDynamic(this, &UUNSHeavyAttackAbility::OnHitDetected);
		}
	}

	PlayAbilityMontage(AttackStep.AttackMontage);

	HitWindowBeginTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, UNSGameplayTags::Event_Ability_HitWindow_Begin, nullptr, false, true);
	HitWindowBeginTask->EventReceived.AddDynamic(this, &UUNSHeavyAttackAbility::OnHitWindowBegin);
	HitWindowBeginTask->ReadyForActivation();

	HitWindowEndTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, UNSGameplayTags::Event_Ability_HitWindow_End, nullptr, false, true);
	HitWindowEndTask->ReadyForActivation();

	EscalationTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, UNSGameplayTags::Event_Attack_Escalate, nullptr, false, true);
	EscalationTask->EventReceived.AddDynamic(this, &UUNSHeavyAttackAbility::OnEscalationRequested);
	EscalationTask->ReadyForActivation();
}

void UUNSHeavyAttackAbility::OnEscalationRequested(FGameplayEventData Payload)
{
	StopAbilityMontage();
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, true);
}

void UUNSHeavyAttackAbility::OnHitWindowBegin(FGameplayEventData Payload)
{
	if (!IsValid(HitDetector))
	{
		return;
	}

	const FVector Direction = GetAvatarActorFromActorInfo()->GetActorForwardVector();
	HitDetector->PerformInstantSwing(Direction, AttackStep.SwingArcDegrees, AttackStep.SwingRadius, AttackStep.ImpactForce, AttackStep.ActiveHitTags);

	// A plain Heavy tap is terminal — only Dash may follow.
	if (UUNSAbilitySystemComponent* ASC = Cast<UUNSAbilitySystemComponent>(GetAbilitySystemComponentFromActorInfo()))
	{
		ASC->NotifyAttackResolved(EUNSAttackChainState::Closed, 0.f);
	}
}

void UUNSHeavyAttackAbility::OnHitDetected(AActor* HitActor, FHitResult HitResult)
{
	if (!IsValid(HitActor))
	{
		return;
	}

	UUNSCombatLibrary::RouteHit(
		HitActor,
		HitResult,
		AttackStep.ImpactForce,
		GetAvatarActorFromActorInfo(),
		AttackStep.DamageEffect,
		GetAbilitySystemComponentFromActorInfo(),
		GetAvatarActorFromActorInfo()->GetActorForwardVector()
	);
}

void UUNSHeavyAttackAbility::OnMontageCompleted()
{
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
}

void UUNSHeavyAttackAbility::OnMontageInterrupted()
{
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, true);
}

void UUNSHeavyAttackAbility::EndAbility(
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
	if (EscalationTask)
	{
		EscalationTask->EndTask();
		EscalationTask = nullptr;
	}
	if (IsValid(HitDetector))
	{
		HitDetector->OnMeleeHit.RemoveDynamic(this, &UUNSHeavyAttackAbility::OnHitDetected);
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
