// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Abilities/UNSThrowHeldItemAbility.h"

#include "AbilitySystemComponent.h"
#include "UNSGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Systems/InventorySystem/UNSInventoryComponent.h"

UUNSThrowHeldItemAbility::UUNSThrowHeldItemAbility()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(UNSGameplayTags::Ability_ThrowHeldItem);
	Tags.AddTag(UNSGameplayTags::Input_LightAttack);

	SetAssetTags(Tags);

	ActivationRequiredTags.AddTag(UNSGameplayTags::State_HoldingItem);
	
	CooldownDuration = .05f;
	CooldownTag = UNSGameplayTags::Cooldown_Throw;
}

void UUNSThrowHeldItemAbility::OnConfirmAction(FGameplayEventData Payload)
{
	Super::OnConfirmAction(Payload);
	
	UAbilitySystemComponent* ASC = CachedActorInfo->AbilitySystemComponent.Get();
	const AActor* Avatar = CachedActorInfo->AvatarActor.Get();
	
	if (UUNSInventoryComponent* InventoryComponent = Avatar->FindComponentByClass<UUNSInventoryComponent>();
		IsValid(InventoryComponent))
	{
		const FVector ThrowDirection = Avatar->GetInstigatorController()->GetControlRotation().Vector();

		if (Avatar->GetLocalRole() == ROLE_AutonomousProxy)
		{
			InventoryComponent->Predict_ThrowItem(ThrowDirection, HeldTime);
		}

		InventoryComponent->Server_ThrowItem(ThrowDirection, HeldTime);
	}
	
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
}

void UUNSThrowHeldItemAbility::OnCancelAction(FGameplayEventData Payload)
{
	Super::OnCancelAction(Payload);
	
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, true);
}
