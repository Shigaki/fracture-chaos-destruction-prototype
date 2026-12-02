// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/InventorySystem/UNSInventoryComponent.h"

#include "AbilitySystemComponent.h"
#include "UNSGameplayTags.h"
#include "Characters/UNSPlayerCharacter.h"
#include "Net/UnrealNetwork.h"
#include "Systems/AbilitySystem/Effects/UNSHoldingItemEffect.h"
#include "Systems/InteractionSystem/Interactables/UNSPickableItem.h"


UUNSInventoryComponent::UUNSInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	HoldingItemEffect = UUNSHoldingItemEffect::StaticClass();
}

void UUNSInventoryComponent::Server_PickupItem_Implementation(AUNSPickableItem* Item)
{
	if (!Item)
	{
		return;
	}
	
	HeldItem = Item;
	if (HeldItem->Pickup(GetOwner<ACharacter>()))
	{
		if (UAbilitySystemComponent* ASC = GetOwner<AUNSPlayerCharacter>()->GetAbilitySystemComponent();
		IsValid(ASC))
		{
			ASC->ApplyGameplayEffectToSelf(HoldingItemEffect.GetDefaultObject(), 1.f, ASC->MakeEffectContext());
		}
	}
}

void UUNSInventoryComponent::Server_DropItem_Implementation()
{
	if (!HeldItem)
	{
		return;
	}
	
	HeldItem->Drop();
	HeldItem = nullptr;
	
	if (UAbilitySystemComponent* ASC = GetOwner<AUNSPlayerCharacter>()->GetAbilitySystemComponent();
		IsValid(ASC))
	{
		ASC->RemoveActiveEffectsWithGrantedTags(FGameplayTagContainer(UNSGameplayTags::State_HoldingItem));
	}
}

void UUNSInventoryComponent::Server_ThrowItem_Implementation(const FVector& Direction, const float ChargeTime)
{
	if (!HeldItem)
	{
		return;
	}
	
	HeldItem->Throw(Direction, ChargeTime);
	HeldItem = nullptr;

	if (UAbilitySystemComponent* ASC = GetOwner<AUNSPlayerCharacter>()->GetAbilitySystemComponent();
		IsValid(ASC))
	{
		ASC->RemoveActiveEffectsWithGrantedTags(FGameplayTagContainer(UNSGameplayTags::State_HoldingItem));
	}
}

void UUNSInventoryComponent::Predict_PickupItem(AUNSPickableItem* Item)
{
	if (!Item)
	{
		return;
	}
	
	HeldItem = Item;
	HeldItem->Pickup(GetOwner<ACharacter>());
}

void UUNSInventoryComponent::Predict_DropItem()
{
	if (!HeldItem)
	{
		return;
	}
	
	HeldItem->Drop();
	HeldItem = nullptr;
}

void UUNSInventoryComponent::Predict_ThrowItem(const FVector& Direction, const float ChargeTime)
{
	if (!HeldItem)
	{
		return;
	}
	
	HeldItem->Throw(Direction, ChargeTime);
	HeldItem = nullptr;
}

void UUNSInventoryComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UUNSInventoryComponent, HeldItem);
}
