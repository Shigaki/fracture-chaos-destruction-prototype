// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/Combat/UNSHitstopComponent.h"

#include "Misc/App.h"

UUNSHitstopComponent::UUNSHitstopComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetComponentTickEnabled(false);
}

void UUNSHitstopComponent::TriggerHitstop(float Duration, float DilationAmount)
{
	if (bHitstopActive)
	{
		return;
	}

	AActor* Owner = GetOwner();
	if (!IsValid(Owner))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Owner is not valid"), *FString(__FUNCTION__));
		return;
	}

	OriginalTimeDilation = Owner->CustomTimeDilation;
	Owner->CustomTimeDilation = DilationAmount;

	HitstopEndRealTime = FApp::GetCurrentTime() + static_cast<double>(Duration);
	bHitstopActive = true;
	SetComponentTickEnabled(true);
}

void UUNSHitstopComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bHitstopActive)
	{
		return;
	}

	if (FApp::GetCurrentTime() >= HitstopEndRealTime)
	{
		AActor* Owner = GetOwner();
		if (IsValid(Owner))
		{
			Owner->CustomTimeDilation = OriginalTimeDilation;
		}
		bHitstopActive = false;
		SetComponentTickEnabled(false);
	}
}
