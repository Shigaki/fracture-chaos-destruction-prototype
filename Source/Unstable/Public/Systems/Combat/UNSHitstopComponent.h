// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UNSHitstopComponent.generated.h"

UCLASS(ClassGroup=(Combat), meta=(BlueprintSpawnableComponent))
class UNSTABLE_API UUNSHitstopComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UUNSHitstopComponent();

	// Freezes the owning actor briefly using CustomTimeDilation driven by real wall-clock time.
	// Safe to call from server multicasts — if hitstop is already active, the call is ignored.
	void TriggerHitstop(float Duration, float DilationAmount = 0.05f);

protected:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

private:
	double HitstopEndRealTime = 0.0;
	bool bHitstopActive = false;
	float OriginalTimeDilation = 1.0f;
};
