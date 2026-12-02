// Fill out your copyright notice in the Description page of Project Settings.

#include "Systems/AbilitySystem/Abilities/Enemy/UNSEnemyChargeAbility.h"

#include "UNSGameplayTags.h"
#include "Characters/UNSEnemyCharacter.h"
#include "Engine/OverlapResult.h"
#include "GameFramework/Character.h"
#include "Helpers/UNSCombatLibrary.h"

UUNSEnemyChargeAbility::UUNSEnemyChargeAbility()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(UNSGameplayTags::Ability_Enemy_Secondary);
	SetAssetTags(Tags);

	CooldownTag = UNSGameplayTags::Cooldown_Enemy_Secondary;
	CooldownDuration = 4.f;
}

void UUNSEnemyChargeAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	CachedHandle = Handle;
	CachedActorInfo = ActorInfo;
	CachedActivationInfo = ActivationInfo;

	AUNSEnemyCharacter* Enemy = Cast<AUNSEnemyCharacter>(ActorInfo->AvatarActor);
	if (!Enemy)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// Lock direction at ability start — prevents steering during wind-up
	if (IsValid(Enemy->CurrentTarget))
	{
		ChargeDirection = (Enemy->CurrentTarget->GetActorLocation() - Enemy->GetActorLocation()).GetSafeNormal2D();
	}
	else
	{
		ChargeDirection = Enemy->GetActorForwardVector().GetSafeNormal2D();
	}

	if (!ChargeDirection.IsNearlyZero())
	{
		Enemy->SetActorRotation(ChargeDirection.Rotation());
	}

	HitActorsDuringCharge.Empty();
	PlayAbilityMontage(ChargeMontage);

	GetWorld()->GetTimerManager().SetTimer(WindUpTimer, this, &UUNSEnemyChargeAbility::BeginCharge, WindUpTime, false);
}

void UUNSEnemyChargeAbility::BeginCharge()
{
	ACharacter* Owner = Cast<ACharacter>(GetAvatarActorFromActorInfo());
	if (!IsValid(Owner)) return;

	// Override XY velocity fully; keep Z so gravity still applies naturally
	Owner->LaunchCharacter(ChargeDirection * ChargeSpeed, true, false);

	// Hit detection at 20 Hz — server only (see TickChargeHit)
	GetWorld()->GetTimerManager().SetTimer(HitCheckTimer, this, &UUNSEnemyChargeAbility::TickChargeHit, 0.05f, true);
	GetWorld()->GetTimerManager().SetTimer(ChargeDurationTimer, this, &UUNSEnemyChargeAbility::EndCharge, ChargeDuration, false);
}

void UUNSEnemyChargeAbility::TickChargeHit()
{
	AActor* Owner = GetAvatarActorFromActorInfo();
	if (!Owner || !Owner->HasAuthority()) return;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Owner);

	TArray<FOverlapResult> Overlaps;
	GetWorld()->OverlapMultiByObjectType(
		Overlaps,
		Owner->GetActorLocation(),
		FQuat::Identity,
		FCollisionObjectQueryParams(ECC_Pawn),
		FCollisionShape::MakeSphere(ChargeHitRadius),
		QueryParams
	);

	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* HitActor = Overlap.GetActor();
		if (!HitActor || HitActorsDuringCharge.Contains(HitActor)) continue;

		HitActorsDuringCharge.Add(HitActor);

		FHitResult HitResult;
		HitResult.HitObjectHandle = FActorInstanceHandle(HitActor);
		HitResult.ImpactPoint = Owner->GetActorLocation();
		HitResult.ImpactNormal = -ChargeDirection;

		UUNSCombatLibrary::RouteHit(
			HitActor, HitResult,
			ChargeImpactForce,
			Owner,
			DamageEffectClass,
			GetAbilitySystemComponentFromActorInfo()
		);
	}
}

void UUNSEnemyChargeAbility::EndCharge()
{
	GetWorld()->GetTimerManager().ClearTimer(HitCheckTimer);
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
}

void UUNSEnemyChargeAbility::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	GetWorld()->GetTimerManager().ClearTimer(WindUpTimer);
	GetWorld()->GetTimerManager().ClearTimer(ChargeDurationTimer);
	GetWorld()->GetTimerManager().ClearTimer(HitCheckTimer);

	HitActorsDuringCharge.Empty();

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
