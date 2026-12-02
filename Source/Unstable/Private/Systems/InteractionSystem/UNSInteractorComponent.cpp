// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/InteractionSystem/UNSInteractorComponent.h"

#include "Systems/InteractionSystem/UNSInteractableInterface.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Systems/InteractionSystem/UNSInteractionSettings.h"

// Sets default values for this component's properties
UUNSInteractorComponent::UUNSInteractorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = 0.05;
	// ...
}


// Called when the game starts
void UUNSInteractorComponent::BeginPlay()
{
	Super::BeginPlay();

	OwningCharacter = GetOwner();
}


// Called every frame
void UUNSInteractorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (!IsValid(OwningCharacter) || !IsValid(OwningCharacter->GetInstigatorController()))
	{
		return;
	}

	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(OwningCharacter);

	TArray<FHitResult> OutHits;

	const UUNSInteractionSettings* Settings = GetDefault<UUNSInteractionSettings>();

	UKismetSystemLibrary::LineTraceMulti(
		GetWorld(),
		OwningCharacter->GetActorLocation(),
		OwningCharacter->GetActorLocation() + OwningCharacter->GetInstigatorController()->GetControlRotation().Vector() * Settings->InteractionRange,
		TraceTypeQuery12,
		false,
		ActorsToIgnore,
		EDrawDebugTrace::None,
		OutHits,
		true, 
	   FLinearColor::Red, 
	   FLinearColor::Green, 
	   1
	);

	AActor* BestCandidate = nullptr;
	
	for (const FHitResult& Hit : OutHits)
	{
		AActor* Actor = Hit.GetActor();

		if (!IsValid(Actor))
		{
			continue;
		}
		
		if (Actor->Implements<UUNSInteractableInterface>())
		{
			BestCandidate = Actor;
			break;
		}
	}

	if (BestCandidate != CurrentInteractableItem)
	{
		if (IsValid(CurrentInteractableItem))
		{
			IUNSInteractableInterface::Execute_OnFocusEnd(CurrentInteractableItem, GetOwner());
		}

		CurrentInteractableItem = BestCandidate;

		if (IsValid(CurrentInteractableItem))
		{
			IUNSInteractableInterface::Execute_OnFocusBegin(CurrentInteractableItem, GetOwner());
		}
	}
}

void UUNSInteractorComponent::TryInteract()
{
	if (IsValid(CurrentInteractableItem))
	{
		Server_RequestInteraction(CurrentInteractableItem);
		IUNSInteractableInterface::Execute_OnFocusBegin(CurrentInteractableItem, GetOwner());
	}
	/*if (!bIsHolding)
	{
		TryPickup();
	}
	else
	{
		TryContextAction();
	}*/
}

void UUNSInteractorComponent::Server_RequestInteraction(AActor* Target)
{
	if (!IsValid(Target))
	{
		return;
	}
	
	if (!Target->Implements<UUNSInteractableInterface>())
	{
		return;
	}
	
	// Server re-validates trace distance (ANTI CHEAT)
	if (!IsTargetInRange(Target))
		return;

	/*EInteractionType Type =
		IInteractInterface::Execute_GetInteractionType(Target, GetOwner());

	if (!CanPerformInteraction(Type))
		return;

	ExecuteInteraction(Type, Target);*/
}

bool UUNSInteractorComponent::IsTargetInRange(const AActor* Target) const
{
	return FVector::Dist2D(GetOwner()->GetActorLocation(), Target->GetActorLocation()) < GetDefault<UUNSInteractionSettings>()->InteractionRange;
}

