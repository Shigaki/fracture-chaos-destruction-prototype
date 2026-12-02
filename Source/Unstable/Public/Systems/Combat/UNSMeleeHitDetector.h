// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "UNSMeleeHitDetector.generated.h"


struct FNSAttackStep;
struct FNSEnemyAttackStep;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnNSMeleeHit, AActor*, HitActor, FHitResult, HitResult);

UCLASS(ClassGroup=(Combat), meta=(BlueprintSpawnableComponent))
class UNSTABLE_API UNSMeleeHitDetector : public UActorComponent
{
	GENERATED_BODY()

	public:
		UNSMeleeHitDetector();

		// Called by player combo ability when hit window opens.
		// Duration drives the arc lerp — pass the Hit Window anim notify's duration.
		void StartSwing(FVector SwingDirection, const FNSAttackStep& Step, float Duration);

		// Called by enemy melee ability when hit window opens
		void StartSwing(FVector SwingDirection, const FNSEnemyAttackStep& Step);

		// Called by combo ability when hit window closes
		void EndSwing();

		// Single instant overlap at the owner's root — no tick, no window.
		// Use for player combo steps in place of StartSwing/EndSwing.
		// Arc filter keeps only actors within ArcDegrees/2 of Direction.
		void PerformInstantSwing(FVector Direction, float ArcDegrees, float Radius, float Force, const FGameplayTagContainer& HitTags);

		// Broadcast to combo ability for routing hits
		UPROPERTY(BlueprintAssignable, Category = "Combat")
		FOnNSMeleeHit OnMeleeHit;

		// What object types this weapon can hit
		// Set in editor — include Pawn, WorldDynamic (destructibles)
		UPROPERTY(EditAnywhere, Category = "Combat")
		TArray<TEnumAsByte<EObjectTypeQuery>> HittableObjectTypes;

		bool IsSwingActive() const { return bSwingActive; }

	protected:
		virtual void BeginPlay() override;
		virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	private:
		void PerformSwingStep(float NormalizedProgress);

		bool bSwingActive = false;

		// Cached step data for current swing
		float SwingArcDegrees = 90.0f;
		float SwingRadius = 120.0f;
		float ImpactForce = 800000.0f;

		FVector SwingOriginDirection = FVector::ForwardVector;

		float SwingElapsed = 0.0f;

		// Drives the arc lerp inside the active hit window.
		// Set when StartSwing is called.
		float SwingDuration = 0.2f;

		// Prevents hitting same actor twice per swing
		TSet<TWeakObjectPtr<AActor>> HitActorsThisSwing;

		// Reused query params — avoids allocation per frame
		FCollisionQueryParams QueryParams;

		FGameplayTagContainer CachedActiveHitTags;
};