// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UNSBaseProjectile.generated.h"

class UGameplayEffect;
class UProjectileMovementComponent;
class USphereComponent;

UCLASS()
class UNSTABLE_API AUNSBaseProjectile : public AActor
{
	GENERATED_BODY()

	public:
		AUNSBaseProjectile();

	protected:
		virtual void BeginPlay() override;

	public:
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
		TObjectPtr<USphereComponent> CollisionComp;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
		TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

		// Set by spawner before BeginPlay via Init()
		UPROPERTY()
		TObjectPtr<AController> InstigatingController;

		UPROPERTY()
		TSubclassOf<UGameplayEffect> DamageEffectClass;

		float ProjectileDamage = 30.0f;
		float ImpactForce = 800000.0f;

		// Called by ability after spawn — sets all runtime data
		void Init(AController* InController, TSubclassOf<UGameplayEffect> InDamageEffect, float InImpactForce);

	protected:
		// Override in subclasses for unique hit behavior
		virtual void OnProjectileHit(UPrimitiveComponent* HitComponent,	AActor* OtherActor,	UPrimitiveComponent* OtherComp,	FVector NormalImpulse, const FHitResult& Hit);

	private:
		UFUNCTION()
		void HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};