// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Commons/UNSBaseAbility.h"
#include "GameFramework/RootMotionSource.h"
#include "UNSDashAbility.generated.h"

USTRUCT()
struct FRootMotionSource_UNSDash : public FRootMotionSource
{
	GENERATED_BODY()

	FVector  DashDirection = FVector::ZeroVector;
	float    DashDistance  = 400.f;

	UPROPERTY()
	UCurveFloat* VelocityCurve = nullptr;

	virtual FRootMotionSource* Clone() const override
	{
		return new FRootMotionSource_UNSDash(*this);
	}

	virtual bool Matches(const FRootMotionSource* Other) const override
	{
		if (!FRootMotionSource::Matches(Other))
		{
			return false;
		}
		
		const FRootMotionSource_UNSDash* OtherDash = static_cast<const FRootMotionSource_UNSDash*>(Other);
		const bool bDirectionMatches = FVector::Coincident(DashDirection, OtherDash->DashDirection, 0.99f);
		const bool bDistanceMatches = FMath::IsNearlyEqual(DashDistance, OtherDash->DashDistance, 1.f);

		return bDirectionMatches && bDistanceMatches;
	}

	virtual bool MatchesAndHasSameState(const FRootMotionSource* Other) const override
	{
		if (!FRootMotionSource::MatchesAndHasSameState(Other))
		{
			return false;
		}
		
		const FRootMotionSource_UNSDash* OtherDash = static_cast<const FRootMotionSource_UNSDash*>(Other);

		return FVector::Coincident(DashDirection, OtherDash->DashDirection, 0.99f)
			&& FMath::IsNearlyEqual(DashDistance, OtherDash->DashDistance, 1.f);
	}

	virtual void PrepareRootMotion(float SimulationTime, float MovementTickTime,
		const ACharacter& Character, const UCharacterMovementComponent& MoveComponent) override
	{
		const float NormalizedTime = FMath::Clamp(GetTime() / Duration, 0.f, 1.f);
		const float CurveValue = IsValid(VelocityCurve) ? VelocityCurve->GetFloatValue(NormalizedTime) : 1.f;
		const float Speed = (DashDistance / Duration) * CurveValue;

		const FVector Delta = FVector(DashDirection.X, DashDirection.Y, 0.f) * Speed * MovementTickTime;

		RootMotionParams.Set(FTransform(Delta));
		SetTime(GetTime() + SimulationTime);
	}

	virtual bool NetSerialize(FArchive& Ar, UPackageMap* Map, bool& bOutSuccess) override
	{
		if (!FRootMotionSource::NetSerialize(Ar, Map, bOutSuccess))
		{
			bOutSuccess = false;
			return false;
		}
		
		DashDirection.NetSerialize(Ar, Map, bOutSuccess);
		Ar << DashDistance;

		bOutSuccess = true;
		return true;
	}
};

template<>
struct TStructOpsTypeTraits<FRootMotionSource_UNSDash> 
	: public TStructOpsTypeTraitsBase2<FRootMotionSource_UNSDash>
{
	enum { WithNetSerializer = true };
};

/**
 * 
 */
UCLASS()
class UNSTABLE_API UUNSDashAbility : public UUNSBaseAbility
{
	GENERATED_BODY()
	
	public:
		UUNSDashAbility();

	protected:
		virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
			const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

		virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		                        const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

		virtual void OnMontageCompleted() override;
		virtual void OnMontageInterrupted() override;

		UPROPERTY(EditDefaultsOnly, Category = "Dash")
		float InvulnerabilityDuration = 0.3f;

		UPROPERTY(EditDefaultsOnly, Category = "Dash")
		TSubclassOf<UGameplayEffect> DashEffect;

		UPROPERTY(EditDefaultsOnly, Category = "Dash")
		FName DashCollisionProfile = TEXT("DashingProfile");

		UPROPERTY(EditDefaultsOnly, Category = "Dash")
		FName DefaultCollisionProfile = TEXT("Pawn");

		FActiveGameplayEffectHandle InvulnerabilityHandle;
};
