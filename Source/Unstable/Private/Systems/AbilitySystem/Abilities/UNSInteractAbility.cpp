// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Abilities/UNSInteractAbility.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "UNSGameplayTags.h"
#include "Systems/InteractionSystem/UNSInteractableInterface.h"
#include "Systems/InteractionSystem/UNSInteractorComponent.h"
#include "Systems/InventorySystem/UNSInventoryComponent.h"

UUNSInteractAbility::UUNSInteractAbility()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(UNSGameplayTags::Ability_Interact);
	Tags.AddTag(UNSGameplayTags::Input_Interact);

	SetAssetTags(Tags);

	CooldownDuration = 0.05f;
	CooldownTag = UNSGameplayTags::Cooldown_Interact;

	ActivationBlockedTags.AddTag(UNSGameplayTags::Cooldown_Interact);
	
}

void UUNSInteractAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
	AActor* Avatar = ActorInfo->AvatarActor.Get();

	AActor* Target = Avatar->FindComponentByClass<UUNSInteractorComponent>()->CurrentInteractableItem;
	UUNSInventoryComponent* InventoryComponent = Avatar->FindComponentByClass<UUNSInventoryComponent>();

	// If State.HoldingItem
	if (ASC->HasMatchingGameplayTag(UNSGameplayTags::State_HoldingItem))
	{
		if (!TryActivateTargetAbility(Target, FGameplayTagContainer(UNSGameplayTags::Ability_UseHeldItem)))
		{
			if (Avatar->GetLocalRole() == ROLE_AutonomousProxy)
			{
				InventoryComponent->Predict_DropItem();
			}
			
			InventoryComponent->Server_DropItem();
		}
	}
	else
	{
		// Not holding → try context action on target
		if (!TryActivateTargetAbility(Target, FGameplayTagContainer(UNSGameplayTags::Ability_Interact)))
		{    
			if (Target && Target->GetClass()->ImplementsInterface(UUNSInteractableInterface::StaticClass()))
			{
				IUNSInteractableInterface::Execute_Interact(Target, Avatar);
			}
		}
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

bool UUNSInteractAbility::TryActivateTargetAbility(AActor* Target, const FGameplayTagContainer& Tags)
{
	if (!Target) return false;

	IAbilitySystemInterface* TargetASCInterface = Cast<IAbilitySystemInterface>(Target);
	if (!TargetASCInterface) return false;

	UAbilitySystemComponent* TargetASC = TargetASCInterface->GetAbilitySystemComponent();
	if (!TargetASC) return false;

	return TargetASC->TryActivateAbilitiesByTag(Tags);
}