// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UNSCharacter.h"
#include "GameplayAbilitySpec.h"
#include "UNSEnemyCharacter.generated.h"

class UNSMeleeHitDetector;
class UGeometryCollectionComponent;
class UUNSEnemyData;
struct FOnAttributeChangeData;

UCLASS()
class UNSTABLE_API AUNSEnemyCharacter : public AUNSCharacter
{
	GENERATED_BODY()

public:
	AUNSEnemyCharacter(const FObjectInitializer& ObjectInitializer);

	virtual void PossessedBy(AController* NewController) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// Set by AUNSEnemyAIController when a player enters perception range
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Replicated)
	TObjectPtr<AActor> CurrentTarget;

	// Assign the matching DA in each enemy Blueprint's Class Defaults
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Enemy")
	TObjectPtr<UUNSEnemyData> EnemyData;

	// Populated in PossessedBy — the AI controller uses these to TryActivateAbility
	FGameplayAbilitySpecHandle PrimaryAbilityHandle;
	FGameplayAbilitySpecHandle SecondaryAbilityHandle;

	// Configure HittableObjectTypes (Pawn, WorldDynamic) in Blueprint
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
	TObjectPtr<UNSMeleeHitDetector> MeleeHitDetector;

	// Pre-fractured geometry collection component. RestCollection is assigned at
	// runtime from EnemyData — do not set it directly in the Blueprint viewport.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Death")
	TObjectPtr<UGeometryCollectionComponent> DeathGeometryCollection;

	// Called on server when health hits 0 — multicasts the visual death and schedules destroy
	void Die();

	UFUNCTION(BlueprintPure, Category="Death")
	bool IsDead() const { return bIsDead; }

	// Called by the AI controller so it can clear its timers before the actor is destroyed
	void NotifyControllerOfDeath();

	// Set by UUNSCombatLibrary::RouteHit on the server before damage kills the enemy.
	// Passed into Multicast_OnDeath so all clients apply the correct scatter direction.
	FVector PendingDeathImpulseDir = FVector::ForwardVector;

	UPROPERTY(EditDefaultsOnly, Category="Death")
	float DeathImpulseStrength = 500000.f;

protected:
	virtual void BeginPlay() override;

private:
	void OnHealthChanged(const FOnAttributeChangeData& Data);

	bool bIsDead = false;

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_OnDeath(FVector ImpactDirection);
};
