// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Abilities/UNSHitReactAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "UNSGameplayTags.h"
#include "Systems/AbilitySystem/Effects/UNSStaggerEffect.h"

UUNSHitReactAbility::UUNSHitReactAbility()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(UNSGameplayTags::Ability_HitReact);
	SetAssetTags(Tags);

	ActivationOwnedTags.AddTag(UNSGameplayTags::State_HitReact);

	CancelAbilitiesWithTag.AddTag(UNSGameplayTags::Ability_LightAttack);
	CancelAbilitiesWithTag.AddTag(UNSGameplayTags::Ability_ChargedAttack);
	CancelAbilitiesWithTag.AddTag(UNSGameplayTags::Ability_DashAttack);

	ActivationBlockedTags.AddTag(UNSGameplayTags::State_Invulnerable);
	ActivationBlockedTags.AddTag(UNSGameplayTags::State_Dead);

	FAbilityTriggerData LightTrigger;
	LightTrigger.TriggerTag = UNSGameplayTags::Event_HitReact_Light;
	LightTrigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(LightTrigger);

	FAbilityTriggerData HeavyTrigger;
	HeavyTrigger.TriggerTag = UNSGameplayTags::Event_HitReact_Heavy;
	HeavyTrigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(HeavyTrigger);

	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;

	StaggerEffect = UUNSStaggerEffect::StaticClass();
}

void UUNSHitReactAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	CachedHandle = Handle;
	CachedActorInfo = ActorInfo;
	CachedActivationInfo = ActivationInfo;

	bIsHeavyHit = TriggerEventData &&
				  TriggerEventData->EventTag == UNSGameplayTags::Event_HitReact_Heavy;

	UAnimMontage* MontageToPlay = bIsHeavyHit ? HeavyHitMontage : LightHitMontage;
	if (!IsValid(MontageToPlay))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	if (bIsHeavyHit && IsValid(StaggerEffect))
	{
		UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
		const FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
		const FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(StaggerEffect, 1.f, Context);
		ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}

	PlayAbilityMontage(MontageToPlay);
}

void UUNSHitReactAbility::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UUNSHitReactAbility::OnMontageCompleted()
{
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
}

void UUNSHitReactAbility::OnMontageInterrupted()
{
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, true);
}

void UUNSHitReactAbility::OnMontageCancelled()
{
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, true);
}
