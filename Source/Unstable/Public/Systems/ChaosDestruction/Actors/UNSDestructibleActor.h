// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "UNSDestructibleActor.generated.h"

struct FChaosBreakEvent;
class UGameplayEffect;

USTRUCT()
struct FActiveDebris
{
	GENERATED_BODY()

	FVector  Location       = FVector::ZeroVector;
	FVector  Velocity       = FVector::ZeroVector;
	float    Radius         = 20.f;
	float    LifeRemaining  = 2.f;
	bool     bActive        = false;

	TSet<AActor*> DamagedActors; // prevents hitting the same enemy twice
};

UCLASS()
class UNSTABLE_API AUNSDestructibleActor : public AActor
{
	GENERATED_BODY()

	public:
		AUNSDestructibleActor();

	protected:
		virtual void BeginPlay() override;
		
		virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

		virtual void Tick(float DeltaSeconds) override;

	public:
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		TObjectPtr<UGeometryCollectionComponent> GeometryCollectionComp;

	    // Tunable in editor — no code recompile needed to iterate
	    /** The strain amount required to trigger the Chaos break. */
	    UPROPERTY(EditAnywhere, Category = "Destruction|Forces")
	    float BreakStrain = 500000.0f;

		UPROPERTY(EditAnywhere, Category = "Destruction|Forces")
		float BreakRadius = 180.0f;
		
		/**  */
	    UPROPERTY(EditAnywhere, Category = "Destruction|Forces")
	    float BreakImpulseStrength = 600000.0f;

	    UPROPERTY(EditAnywhere, Category = "Destruction|Damage")
	    float DebrisImpactDamage = 25.0f;

		// GameplayEffect used when debris hits a character. Must use Set By Caller magnitude with Data.Damage tag.
		UPROPERTY(EditDefaultsOnly, Category = "Destruction|Damage")
		TSubclassOf<UGameplayEffect> DebrisDamageEffect;

		UPROPERTY(EditAnywhere, Category = "Destruction|Collision")
		TArray<FName> LevelCollisionProfileNames = {"None", "Debris"};

		// Server RPC — called by weapon
	    UFUNCTION(BlueprintCallable, Category = "Destruction")
	    void ReceiveImpact(FVector HitDirection, FVector HitPoint, float ImpactForce, int32 HitItemIndex);

	private:
	    // Replicated break state
	    UPROPERTY(ReplicatedUsing = OnRep_BrokenState)
	    bool bHasBroken = false;

	    UPROPERTY(ReplicatedUsing = OnRep_BrokenState)
	    FVector_NetQuantizeNormal ReplicatedImpactDirection = FVector::ZeroVector;

		UPROPERTY(ReplicatedUsing = OnRep_BrokenState)
		FVector_NetQuantize ReplicatedImpactPoint = FVector::ZeroVector;

		UPROPERTY(ReplicatedUsing = OnRep_BrokenState)
		int32 ReplicatedHitItemIndex = 0;
		
	    UFUNCTION()
	    void OnRep_BrokenState();

	    // Server-only logic
	    void ExecuteBreak(FVector HitDirection, FVector HitPoint, int32 HitItemIndex);
	    void ApplyDirectionalImpulse(FVector HitDirection, FVector HitPoint, int32 HitItemIndex);

	    UFUNCTION()
	    void OnBreakEvent(const FChaosBreakEvent& BreakEvent);

		TArray<FActiveDebris> ActiveDebrisList;

		bool bBreakEventBound;
};
