// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/Combat/UNSAnimNotifyState_HitWindow.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "UNSGameplayTags.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Actor.h"

UUNSAnimNotifyState_HitWindow::UUNSAnimNotifyState_HitWindow()
{
	BeginEventTag = UNSGameplayTags::Event_Ability_HitWindow_Begin;
	EndEventTag = UNSGameplayTags::Event_Ability_HitWindow_End;
}

void UUNSAnimNotifyState_HitWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (!IsValid(MeshComp))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] MeshComp is not valid"), *FString(__FUNCTION__));
		return;
	}

	AActor* Owner = MeshComp->GetOwner();
	if (!IsValid(Owner))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Owner is not valid"), *FString(__FUNCTION__));
		return;
	}

	if (!BeginEventTag.IsValid())
	{
		return;
	}

	FGameplayEventData Payload;
	Payload.EventTag = BeginEventTag;
	Payload.Instigator = Owner;
	Payload.Target = Owner;
	Payload.EventMagnitude = TotalDuration;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Owner, BeginEventTag, Payload);
}

void UUNSAnimNotifyState_HitWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] MeshComp is not valid"), *FString(__FUNCTION__));
		return;
	}

	AActor* Owner = MeshComp->GetOwner();
	if (!IsValid(Owner))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Owner is not valid"), *FString(__FUNCTION__));
		return;
	}

	if (!EndEventTag.IsValid())
	{
		return;
	}

	FGameplayEventData Payload;
	Payload.EventTag = EndEventTag;
	Payload.Instigator = Owner;
	Payload.Target = Owner;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Owner, EndEventTag, Payload);
}
