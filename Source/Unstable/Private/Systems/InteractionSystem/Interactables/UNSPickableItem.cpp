// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/InteractionSystem/Interactables/UNSPickableItem.h"

#include "Characters/UNSCharacter.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"
#include "Systems/InventorySystem/UNSInventoryComponent.h"
#include "Systems/InventorySystem/UNSInventorySettings.h"


AUNSPickableItem::AUNSPickableItem()
{
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	Mesh->SetIsReplicated(true);
	SetReplicateMovement(true);

	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Mesh->SetSimulatePhysics(true);
}

void AUNSPickableItem::Interact_Implementation(AActor* Interactor)
{
	if (UUNSInventoryComponent* InventoryComponent = Interactor->FindComponentByClass<UUNSInventoryComponent>();
		IsValid(InventoryComponent))
	{
		if (Interactor->GetLocalRole() == ROLE_AutonomousProxy)
		{
			InventoryComponent->Predict_PickupItem(this);
		}
		
		InventoryComponent->Server_PickupItem(this);
	}
}

bool AUNSPickableItem::Pickup(ACharacter* Character)
{
	if (IsValid(GetOwner()))
	{
		UE_LOG(LogActor, Warning, TEXT("%hs: %s already belongs to %s."), __FUNCTION__, *GetName(), *GetOwner()->GetName());
		return false;
	}
	
	if (!IsValid(Character))
	{
		return false;
	}
	
	SetOwner(Character);

	Mesh->SetSimulatePhysics(false);

	AttachToComponent(
		Character->GetMesh(),
		FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		"interactionSocket"
	);
	
	return true;
}

void AUNSPickableItem::Drop()
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	Mesh->SetSimulatePhysics(true);

	SetOwner(nullptr);
}

void AUNSPickableItem::Throw(const FVector& Direction, const float ChargeTime)
{
	Drop();
	
	const UUNSInventorySettings* Settings = GetDefault<UUNSInventorySettings>();
	const float Strength = UKismetMathLibrary::MapRangeClamped(ChargeTime, 0.f, Settings->MaxChargeTime, Settings->MinThrowStrength, Settings->MaxThrowStrength);
	Mesh->AddImpulse(Direction * Strength, NAME_None, true);
}
