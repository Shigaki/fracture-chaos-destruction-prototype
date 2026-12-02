// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UNSMovementComponent.generated.h"

UENUM(BlueprintType)
enum class ECustomMovementMode : uint8
{
	None,
	Dash
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UNSTABLE_API UUNSMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

	public:
		void StartDash(const FVector& Direction);
		virtual void PhysCustom(float DeltaTime, int32 Iterations) override;
		void PhysDash(float DeltaTime, int32 Iterations);
		void EndDash();

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dash")
		FVector DashDirection;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dash")
		float DashSpeed = 2400.f;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dash")
		float DashDuration = 0.2f;
	
	private:
		float DashTimeRemaining = 0.f;
		bool bIsDashing = false;
};
