// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/UNSAbilitySystemComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "UNSGameplayTags.h"
#include "Systems/AbilitySystem/Abilities/UNSAttackChainAbility.h"

void UUNSAbilitySystemComponent::AbilityInputTagPressed(FGameplayTag InputTag)
{
	if (!InputBoundAbilities.Contains(InputTag))
	{
		return;
	}
	
	for (const FGameplayAbilitySpecHandle& Handle : InputBoundAbilities[InputTag])
	{
		FGameplayAbilitySpec* Spec = FindAbilitySpecFromHandle(Handle);

		if (!Spec)
			continue;

		Spec->InputPressed = true;
		
		if (Spec->IsActive())
		{
			AbilitySpecInputPressed(*Spec);
		}
		else
		{
			TryActivateAbility(Handle);
		}
	}

}

void UUNSAbilitySystemComponent::AbilityInputTagReleased(FGameplayTag InputTag)
{
	if (!InputBoundAbilities.Contains(InputTag))
	{
		return;
	}
	
	for (const FGameplayAbilitySpecHandle& Handle : InputBoundAbilities[InputTag])
	{
		FGameplayAbilitySpec* Spec = FindAbilitySpecFromHandle(Handle);

		if (!Spec)
			continue;

		Spec->InputPressed = false;

		if (Spec->IsActive())
		{
			AbilitySpecInputReleased(*Spec);
		}
	}
}

void UUNSAbilitySystemComponent::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	Super::OnGiveAbility(AbilitySpec);

	const UGameplayAbility* Ability = AbilitySpec.Ability;

	if (!Ability)
		return;

	for (const FGameplayTag& Tag : Ability->GetAssetTags())
	{
		if (Tag.MatchesTag(UNSGameplayTags::Input))
		{
			InputBoundAbilities.FindOrAdd(Tag).Add(AbilitySpec.Handle);
		}
	}
}

void UUNSAbilitySystemComponent::HandleAbilityActivated(const FGameplayEventData& Payload) const
{
	OnAbilityActivated.Broadcast(Payload);
}

void UUNSAbilitySystemComponent::HandleAbilityDeactivated(const FGameplayEventData& Payload) const
{
	OnAbilityDeactivated.Broadcast(Payload);
}

void UUNSAbilitySystemComponent::NotifyAttackResolved(EUNSAttackChainState NextState, float ChainWindowDuration)
{
	ChainState = NextState;

	GetWorld()->GetTimerManager().ClearTimer(ChainWindowTimer);

	if (ChainWindowDuration > 0.f)
	{
		GetWorld()->GetTimerManager().SetTimer(ChainWindowTimer, [this]()
		{
			ChainState = EUNSAttackChainState::Open;
		}, ChainWindowDuration, false);
	}
}

void UUNSAbilitySystemComponent::RequestAttackEscalation(EUNSAttackFamily Family, float ElapsedHold)
{
	AActor* Avatar = GetAvatarActor();
	if (!IsValid(Avatar))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Avatar is not valid"), *FString(__FUNCTION__));
		return;
	}

	// Synchronous — any active Light/Heavy ability listening for this tears its in-flight step down
	// before SendGameplayEventToActor returns, so the Trigger send below never races the teardown.
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		Avatar, UNSGameplayTags::Event_Attack_Escalate, FGameplayEventData());

	const FGameplayTag TriggerTag = (Family == EUNSAttackFamily::Light)
		? UNSGameplayTags::Event_Attack_TriggerCharged
		: UNSGameplayTags::Event_Attack_TriggerHeavyCharged;

	FGameplayEventData EventPayload;
	EventPayload.EventTag = TriggerTag;
	EventPayload.Instigator = Avatar;
	EventPayload.Target = Avatar;
	EventPayload.EventMagnitude = ElapsedHold;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Avatar, TriggerTag, EventPayload);
}
