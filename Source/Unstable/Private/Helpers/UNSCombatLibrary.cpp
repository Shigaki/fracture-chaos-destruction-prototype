// Fill out your copyright notice in the Description page of Project Settings.


#include "Helpers/UNSCombatLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "Systems/ChaosDestruction/Actors/UNSDestructibleActor.h"
#include "Characters/UNSEnemyCharacter.h"

void UUNSCombatLibrary::RouteHit(AActor* HitActor, const FHitResult& HitResult, float ImpactForce,
                                 AActor* Instigator, TSubclassOf<UGameplayEffect> DamageEffectClass,
                                 UAbilitySystemComponent* InstigatorASC, FVector ImpactDirOverride)
{
	if (!HitActor)
	{
		return;
	}

	// Route to destructible
	if (AUNSDestructibleActor* DestructibleActor = Cast<AUNSDestructibleActor>(HitActor))
	{
		FVector ImpactDir;
		if (!ImpactDirOverride.IsNearlyZero())
		{
			ImpactDir = ImpactDirOverride;
			ImpactDir.Z = 0.f;
			ImpactDir.Normalize();
		}
		else
		{
			ImpactDir = HitActor->GetActorLocation() - Instigator->GetActorLocation();
			ImpactDir.Z = 0.0f;
			ImpactDir.Normalize();
		}

		DestructibleActor->ReceiveImpact(
			ImpactDir,
			HitResult.ImpactPoint,
			ImpactForce,
			HitResult.Item
		);
		return;
	}

	// Route to enemy via GAS
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitActor);

	if (!TargetASC || !InstigatorASC || !DamageEffectClass) return;

	FGameplayEffectContextHandle Context = InstigatorASC->MakeEffectContext();
	Context.AddInstigator(Instigator, Instigator);
	Context.AddHitResult(HitResult);

	const FGameplayEffectSpecHandle Spec = InstigatorASC->MakeOutgoingSpec(DamageEffectClass, 1.0f, Context);
	
	InstigatorASC->ApplyGameplayEffectSpecToTarget(*Spec.Data.Get(), TargetASC);

	// Store impact direction so the death GC scatter matches the hit
	if (Instigator)
	{
		if (AUNSEnemyCharacter* Enemy = Cast<AUNSEnemyCharacter>(HitActor))
		{
			FVector Dir = HitActor->GetActorLocation() - Instigator->GetActorLocation();
			Dir.Z = 0.f;
			Enemy->PendingDeathImpulseDir = Dir.GetSafeNormal();
		}
	}
}

void UUNSCombatLibrary::ApplyWorldDamage(AActor* Target, AActor* WorldInstigator,
	TSubclassOf<UGameplayEffect> DamageEffectClass)
{
	if (!Target || !DamageEffectClass) return;

	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target);
	if (!TargetASC) return;

	FGameplayEffectContextHandle Context = TargetASC->MakeEffectContext();
	if (WorldInstigator)
	{
		Context.AddInstigator(WorldInstigator, WorldInstigator);
	}

	const FGameplayEffectSpecHandle Spec = TargetASC->MakeOutgoingSpec(DamageEffectClass, 1.0f, Context);
	TargetASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
}
