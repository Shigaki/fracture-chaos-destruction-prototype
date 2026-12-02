// Fill out your copyright notice in the Description page of Project Settings.

#include "Systems/AbilitySystem/Abilities/Enemy/UNSEnemyMeleeAbility.h"

#include "AbilitySystemComponent.h"
#include "UNSGameplayTags.h"
#include "Characters/UNSEnemyCharacter.h"
#include "GameFramework/Character.h"
#include "Helpers/UNSCombatLibrary.h"
#include "Systems/Combat/UNSEnemyAttackData.h"
#include "Systems/Combat/UNSMeleeHitDetector.h"

UUNSEnemyMeleeAbility::UUNSEnemyMeleeAbility()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(UNSGameplayTags::Ability_Enemy_Primary);
	SetAssetTags(Tags);

	CooldownTag = UNSGameplayTags::Cooldown_Enemy_Primary;
	CooldownDuration = 1.5f;
}

void UUNSEnemyMeleeAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	CachedHandle = Handle;
	CachedActorInfo = ActorInfo;
	CachedActivationInfo = ActivationInfo;

	if (!IsValid(AttackData) || AttackData->Steps.IsEmpty())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (const ACharacter* Owner = Cast<ACharacter>(ActorInfo->AvatarActor))
	{
		HitDetector = Owner->FindComponentByClass<UNSMeleeHitDetector>();
		if (IsValid(HitDetector))
		{
			HitDetector->OnMeleeHit.AddDynamic(this, &UUNSEnemyMeleeAbility::OnHitDetected);
		}
	}

	CurrentSlash = 0;
	ActorInfo->AbilitySystemComponent->AddLooseGameplayTag(UNSGameplayTags::State_Attacking);
	ExecuteSlash(0);
}

void UUNSEnemyMeleeAbility::ExecuteSlash(int32 SlashIndex)
{
	if (!IsValid(AttackData) || !AttackData->Steps.IsValidIndex(SlashIndex))
	{
		EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
		return;
	}

	const FNSEnemyAttackStep& Step = AttackData->Steps[SlashIndex];
	PlayAbilityMontage(Step.AttackMontage);

	GetWorld()->GetTimerManager().SetTimer(HitWindowOpenTimer, [this, SlashIndex]()
	{
		if (!IsValid(AttackData) || !AttackData->Steps.IsValidIndex(SlashIndex) || !IsValid(HitDetector)) return;
		const FVector Dir = GetAvatarActorFromActorInfo()->GetActorForwardVector();
		HitDetector->StartSwing(Dir, AttackData->Steps[SlashIndex]);
	}, Step.HitWindowStart, false);

	GetWorld()->GetTimerManager().SetTimer(HitWindowCloseTimer, [this]()
	{
		if (IsValid(HitDetector)) HitDetector->EndSwing();
	}, Step.HitWindowEnd, false);
}

void UUNSEnemyMeleeAbility::OnMontageCompleted()
{
	const int32 NextSlash = CurrentSlash + 1;
	if (IsValid(AttackData) && AttackData->Steps.IsValidIndex(NextSlash))
	{
		CurrentSlash = NextSlash;
		ExecuteSlash(CurrentSlash);
	}
	else
	{
		EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
	}
}

void UUNSEnemyMeleeAbility::OnMontageInterrupted()
{
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, true);
}

void UUNSEnemyMeleeAbility::OnHitDetected(AActor* HitActor, FHitResult HitResult)
{
	if (!IsValid(HitActor) || !IsValid(AttackData) || !AttackData->Steps.IsValidIndex(CurrentSlash)) return;

	if (Cast<AUNSEnemyCharacter>(HitActor)) return;

	const FNSEnemyAttackStep& Step = AttackData->Steps[CurrentSlash];
	UUNSCombatLibrary::RouteHit(
		HitActor, HitResult,
		Step.ImpactForce,
		GetAvatarActorFromActorInfo(),
		Step.DamageEffect,
		GetAbilitySystemComponentFromActorInfo()
	);
}

void UUNSEnemyMeleeAbility::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	if (IsValid(HitDetector))
	{
		HitDetector->EndSwing();
		HitDetector->OnMeleeHit.RemoveDynamic(this, &UUNSEnemyMeleeAbility::OnHitDetected);
	}

	GetWorld()->GetTimerManager().ClearTimer(HitWindowOpenTimer);
	GetWorld()->GetTimerManager().ClearTimer(HitWindowCloseTimer);

	if (ActorInfo)
	{
		if (UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get())
		{
			ASC->RemoveLooseGameplayTag(UNSGameplayTags::State_Attacking);
		}
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
