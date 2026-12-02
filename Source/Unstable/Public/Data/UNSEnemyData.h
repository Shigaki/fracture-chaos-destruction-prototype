#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "UNSEnemyData.generated.h"

class UGameplayAbility;
class UGeometryCollection;

UCLASS(BlueprintType)
class UNSTABLE_API UUNSEnemyData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	// ── Stats ──────────────────────────────────────────────────────────────────

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Stats", meta=(ClampMin="1"))
	float MaxHealth = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Stats", meta=(ClampMin="1"))
	float MoveSpeed = 400.f;

	// ── Abilities ──────────────────────────────────────────────────────────────

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Abilities")
	TSubclassOf<UGameplayAbility> PrimaryAbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Abilities")
	TSubclassOf<UGameplayAbility> SecondaryAbilityClass;

	// ── Combat ─────────────────────────────────────────────────────────────────

	// Distance at which the primary ability triggers (melee range)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat", meta=(ClampMin="0"))
	float PrimaryAttackRange = 200.f;

	// Distance at which the secondary ability triggers — must be > PrimaryAttackRange
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat", meta=(ClampMin="0"))
	float SecondaryAttackRange = 450.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat")
	bool bHasSecondaryAbility = false;

	// If > 0, enemy backs away to this distance after each attack before re-engaging.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat", meta=(ClampMin="0"))
	float RepositionMinDistance = 0.f;

	// Seconds the enemy idles after finishing an attack before chasing or repositioning.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat", meta=(ClampMin="0"))
	float PostAttackWaitTime = 0.f;

	// ── Movement ───────────────────────────────────────────────────────────────

	// Max wander distance from spawn point while idle
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement", meta=(ClampMin="0"))
	float WanderRadius = 600.f;

	// Seconds to wait at each wander destination before picking the next
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement", meta=(ClampMin="0"))
	float WanderWaitTime = 2.f;

	// ── Perception ─────────────────────────────────────────────────────────────

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Perception", meta=(ClampMin="0"))
	float SightRadius = 2000.f;

	// Must be >= SightRadius
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Perception", meta=(ClampMin="0"))
	float LoseSightRadius = 2500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Perception", meta=(ClampMin="0", ClampMax="180"))
	float PeripheralVisionAngleDegrees = 80.f;

	// ── Death ──────────────────────────────────────────────────────────────────

	// Pre-fractured geometry collection for Chaos death VFX.
	// Leave null to use ragdoll fallback.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Death")
	TObjectPtr<UGeometryCollection> DeathGeometryCollection;

	// Seconds after death before the actor is removed from the world
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Death", meta=(ClampMin="0"))
	float DeathLifespan = 5.f;
};
