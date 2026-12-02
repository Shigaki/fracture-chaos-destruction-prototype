// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Abilities/Commons/UNSChargedAbility.h"

#include "UNSGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitInputRelease.h"
#include "Systems/InventorySystem/UNSInventorySettings.h"


UUNSChargedAbility::UUNSChargedAbility()
{
	bReplicateInputDirectly = true;

	UIEvent_AbilityStarted = UNSGameplayTags::UIEvent_ChargeStarted;
	UIEvent_AbilityEnded = UNSGameplayTags::UIEvent_ChargeReleased;
}

void UUNSChargedAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                         const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                         const FGameplayEventData* TriggerEventData)
{
	// TriggerEventData->EventMagnitude carries elapsed hold time from a press that escalated out of
	// a light/heavy attack step rather than starting cold — see UUNSAbilitySystemComponent::
	// RequestAttackEscalation. A plain cold hold (no escalation) gets EventMagnitude == 0, unchanged.
	ChargeStartTime = GetWorld()->GetTimeSeconds() - (TriggerEventData ? TriggerEventData->EventMagnitude : 0.f);

	CachedHandle = Handle;
	CachedActorInfo = ActorInfo;
	CachedActivationInfo = ActivationInfo;
	CachedTriggerEventData = TriggerEventData;
	
	UAbilityTask_WaitGameplayEvent* ConfirmTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, UNSGameplayTags::Event_ConfirmActionReleased);
	ConfirmTask->EventReceived.AddDynamic(this, &UUNSChargedAbility::OnConfirmAction);
	ConfirmTask->ReadyForActivation();

	UAbilityTask_WaitGameplayEvent* CancelTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, UNSGameplayTags::Event_CancelAction);
	CancelTask->EventReceived.AddDynamic(this, &UUNSChargedAbility::OnCancelAction);
	CancelTask->ReadyForActivation();

	Notify_AbilityStarted(UIEvent_AbilityStarted);
}

void UUNSChargedAbility::OnConfirmAction(FGameplayEventData Payload)
{
	const UUNSInventorySettings* Settings = GetDefault<UUNSInventorySettings>();
	HeldTime = FMath::Clamp(GetWorld()->GetTimeSeconds() - ChargeStartTime, 0.f, Settings->MaxChargeTime);
}

void UUNSChargedAbility::OnCancelAction(FGameplayEventData Payload)
{
}
