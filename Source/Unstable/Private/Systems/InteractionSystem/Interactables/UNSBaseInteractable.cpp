// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/InteractionSystem/Interactables/UNSBaseInteractable.h"

#include "Components/WidgetComponent.h"


AUNSBaseInteractable::AUNSBaseInteractable()
{
	PrimaryActorTick.bCanEverTick = false;

	InteractionWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("InteractionWidget"));
	InteractionWidget->SetVisibility(false);

	bReplicates = true;
}

void AUNSBaseInteractable::OnFocusBegin_Implementation(AActor* Interactor)
{
	IUNSInteractableInterface::OnFocusBegin_Implementation(Interactor);
	
	if (IsValid(InteractionWidget))
	{
		InteractionWidget->SetVisibility(true);
	}
}

void AUNSBaseInteractable::OnFocusEnd_Implementation(AActor* Interactor)
{
	IUNSInteractableInterface::OnFocusEnd_Implementation(Interactor);

	if (IsValid(InteractionWidget))
	{
		InteractionWidget->SetVisibility(false);
	}
}

void AUNSBaseInteractable::Interact_Implementation(AActor* Interactor)
{
	IUNSInteractableInterface::Interact_Implementation(Interactor);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, FString::Printf(TEXT("%s interacts with %s."), *Interactor->GetName(), *this->GetName()));
	}
}


