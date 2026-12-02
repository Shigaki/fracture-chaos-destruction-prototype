// Fill out your copyright notice in the Description page of Project Settings.

#include "Systems/AbilitySystem/Abilities/UNSDashAttackAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "UNSGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "GameFramework/Character.h"
#include "Helpers/UNSCombatLibrary.h"
#include "Systems/AbilitySystem/UNSAbilitySystemComponent.h"
#include "Systems/Combat/UNSMeleeHitDetector.h"

UUNSDashAttackAbility::UUNSDashAttackAbility()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(UNSGameplayTags::Ability_DashAttack);
	Tags.AddTag(UNSGameplayTags::Input_LightAttack);
	SetAssetTags(Tags);

	// Only fires when the dash is active
	ActivationRequiredTags.AddTag(UNSGameplayTags::State_Dashing);
}

void UUNSDashAttackAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	CachedHandle = Handle;
	CachedActorInfo = ActorInfo;
	CachedActivationInfo = ActivationInfo;

	// A combo is already active — don't swing, just forward the press into the light combo's own
	// input buffer (same event UUNSLightAttackAbility's ChainInputTask listens for) so it continues
	// instead of being silently dropped (the normal router, UUNSAttackChainAbility, is itself
	// blocked by State.Dashing and can't do this handoff on its own).
	if (UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
		IsValid(ASC) && ASC->HasMatchingGameplayTag(UNSGameplayTags::State_Attacking))
	{
		AActor* Avatar = ActorInfo->AvatarActor.Get();
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			Avatar, UNSGameplayTags::Event_Attack_TriggerLight, FGameplayEventData());
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	if (const ACharacter* Char = Cast<ACharacter>(ActorInfo->AvatarActor.Get()))
	{
		HitDetector = Char->FindComponentByClass<UNSMeleeHitDetector>();
		if (IsValid(HitDetector))
		{
			HitDetector->OnMeleeHit.AddDynamic(this, &UUNSDashAttackAbility::OnHitDetected);
		}
	}

	PlayAbilityMontage(AttackStep.AttackMontage);

	HitWindowBeginTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, UNSGameplayTags::Event_Ability_HitWindow_Begin, nullptr, false, true);
	HitWindowBeginTask->EventReceived.AddDynamic(this, &UUNSDashAttackAbility::OnHitWindowBegin);
	HitWindowBeginTask->ReadyForActivation();

	HitWindowEndTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, UNSGameplayTags::Event_Ability_HitWindow_End, nullptr, false, true);
	HitWindowEndTask->ReadyForActivation();
}

void UUNSDashAttackAbility::OnHitWindowBegin(FGameplayEventData Payload)
{
	if (!IsValid(HitDetector))
	{
		return;
	}

	const FVector Direction = GetAvatarActorFromActorInfo()->GetActorForwardVector();
	HitDetector->PerformInstantSwing(Direction, AttackStep.SwingArcDegrees, AttackStep.SwingRadius, AttackStep.ImpactForce, AttackStep.ActiveHitTags);

	// Dash-attack can chain into anything — confirmed in design.
	if (UUNSAbilitySystemComponent* ASC = Cast<UUNSAbilitySystemComponent>(GetAbilitySystemComponentFromActorInfo()))
	{
		const float Window = IsValid(AttackStep.AttackMontage) ? AttackStep.AttackMontage->GetPlayLength() + 0.5f : 0.5f;
		ASC->NotifyAttackResolved(EUNSAttackChainState::Open, Window);
	}
}

void UUNSDashAttackAbility::OnHitDetected(AActor* HitActor, FHitResult HitResult)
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

void UUNSDashAttackAbility::OnMontageCompleted()
{
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
}

void UUNSDashAttackAbility::OnMontageInterrupted()
{
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, true);
}

void UUNSDashAttackAbility::EndAbility(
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
	if (IsValid(HitDetector))
	{
		HitDetector->OnMeleeHit.RemoveDynamic(this, &UUNSDashAttackAbility::OnHitDetected);
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
