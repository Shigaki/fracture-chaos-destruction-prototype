// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UNSCombatLibrary.generated.h"

class UAbilitySystemComponent;
class UGameplayEffect;
/**
 * 
 */
UCLASS()
class UNSTABLE_API UUNSCombatLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

	public:
		// Routes a hit to the correct system — destructible or enemy
		// Call this from both MeleeHitDetector and ArcaneProjectile
		static void RouteHit(
			AActor* HitActor,
			const FHitResult& HitResult,
			float ImpactForce,
			AActor* Instigator,
			TSubclassOf<UGameplayEffect> DamageEffectClass,
			UAbilitySystemComponent* InstigatorASC,
			FVector ImpactDirOverride = FVector::ZeroVector
		);

		// Applies GAS damage from a non-ASC source (world actors, debris, traps).
		// Uses the target's own ASC to apply the effect to itself.
		static void ApplyWorldDamage(
			AActor* Target,
			AActor* WorldInstigator,
			TSubclassOf<UGameplayEffect> DamageEffectClass
		);
};
