// Fill out your copyright notice in the Description page of Project Settings.


#include "CMC/UNSMovementComponent.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"


void UUNSMovementComponent::StartDash(const FVector& Direction)
{
	DashDirection = Direction.GetSafeNormal2D();
	DashTimeRemaining = DashDuration;
	bIsDashing = true;

	// Remove friction so dash is clean
	GroundFriction = 0.f;
	BrakingFrictionFactor = 0.f;

	// Optional: flatten velocity
	Velocity = FVector::ZeroVector;

	// Switch to custom mode
	SetMovementMode(MOVE_Custom, (uint8)ECustomMovementMode::Dash);

	// --- Collision handling (phase through actors, not walls)
	if (UCapsuleComponent* Capsule = CharacterOwner->GetCapsuleComponent())
	{
		Capsule->SetCollisionProfileName(TEXT("DashingProfile"));
	}
}

void UUNSMovementComponent::PhysCustom(float DeltaTime, int32 Iterations)
{
	if (CustomMovementMode == (uint8)ECustomMovementMode::Dash)
	{
		PhysDash(DeltaTime, Iterations);
		return;
	}

	Super::PhysCustom(DeltaTime, Iterations);
}

void UUNSMovementComponent::PhysDash(float DeltaTime, int32 Iterations)
{
	if (!bIsDashing)
		return;

	if (DashTimeRemaining <= 0.f)
	{
		EndDash();
		return;
	}

	DashTimeRemaining -= DeltaTime;

	FVector MoveDelta = DashDirection * DashSpeed * DeltaTime;

	FHitResult Hit;
	SafeMoveUpdatedComponent(
		MoveDelta,
		UpdatedComponent->GetComponentQuat(),
		true,
		Hit
	);

	if (Hit.IsValidBlockingHit())
	{
		// Slide along walls instead of stopping
		SlideAlongSurface(
			MoveDelta,
			1.f - Hit.Time,
			Hit.Normal,
			Hit,
			false
		);
	}

	// Keep grounded (prevents your "falling glitch")
	MaintainHorizontalGroundVelocity();
}

void UUNSMovementComponent::EndDash()
{
	bIsDashing = false;

	// Restore movement
	GroundFriction = 8.f; // or your default
	BrakingFrictionFactor = 2.f;

	SetMovementMode(MOVE_Walking);

	// Restore collision
	if (UCapsuleComponent* Capsule = CharacterOwner->GetCapsuleComponent())
	{
		Capsule->SetCollisionProfileName(TEXT("Pawn"));
	}
}