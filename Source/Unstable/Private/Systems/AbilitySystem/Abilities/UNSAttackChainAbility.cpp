// Fill out your copyright notice in the Description page of Project Settings.

#include "Systems/AbilitySystem/Abilities/UNSAttackChainAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "UNSGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Characters/UNSPlayerCharacter.h"
#include "Systems/AbilitySystem/UNSAbilitySystemComponent.h"

UUNSAttackChainAbility::UUNSAttackChainAbility()
{
	// Light-configured default out of the box (matches Family's default) — the asset tag is what
	// UUNSAbilitySystemComponent::OnGiveAbility scans to bind this ability to an input tag, so it
	// must actually be Input.LightAttack/Input.HeavyAttack, not just the generic "Ability" tag.
	// The Heavy-configured Blueprint instance overrides both AssetTags (Input.HeavyAttack) and Family.
	FGameplayTagContainer Tags;
	Tags.AddTag(UNSGameplayTags::Input_LightAttack);
	SetAssetTags(Tags);

	// UUNSDashAttackAbility is also bound to Input.LightAttack (fires while State.Dashing) — block the
	// coordinator here so a dash-attack press doesn't also race the tap/hold arbiter into a light
	// or charged attack at the same time.
	ActivationBlockedTags.AddTag(UNSGameplayTags::State_Dashing);
	ActivationBlockedTags.AddTag(UNSGameplayTags::State_HoldingItem);
	ActivationBlockedTags.AddTag(UNSGameplayTags::State_HitReact);
	ActivationBlockedTags.AddTag(UNSGameplayTags::State_Staggered);
}

void UUNSAttackChainAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	CachedHandle = Handle;
	CachedActorInfo = ActorInfo;
	CachedActivationInfo = ActivationInfo;
	bResolved = false;

	UUNSAbilitySystemComponent* ASC = Cast<UUNSAbilitySystemComponent>(ActorInfo->AbilitySystemComponent.Get());
	if (!IsValid(ASC))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	const EUNSAttackChainState ChainState = ASC->GetAttackChainState();

	if (ChainState == EUNSAttackChainState::Closed)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	if (Family == EUNSAttackFamily::Light && ChainState == EUNSAttackChainState::RequireHeavy)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	if (AUNSPlayerCharacter* PlayerCharacter = Cast<AUNSPlayerCharacter>(GetAvatarActorFromActorInfo()))
	{
		PlayerCharacter->FaceCursor();
	}

	// Fire the tap attack immediately — zero input delay. Everything below is just a watchdog for
	// whether the button stays held long enough afterward to escalate into Charged/Special.
	PressTime = GetWorld()->GetTimeSeconds();

	const FGameplayTag TapTriggerTag = (Family == EUNSAttackFamily::Light)
		? UNSGameplayTags::Event_Attack_TriggerLight
		: UNSGameplayTags::Event_Attack_TriggerHeavy;

	FGameplayEventData TapPayload;
	TapPayload.EventTag = TapTriggerTag;
	TapPayload.Instigator = GetAvatarActorFromActorInfo();
	TapPayload.Target = GetAvatarActorFromActorInfo();

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetAvatarActorFromActorInfo(), TapTriggerTag, TapPayload);

	HoldTask = UAbilityTask_WaitDelay::WaitDelay(this, HoldToEscalateThreshold);
	HoldTask->OnFinish.AddDynamic(this, &UUNSAttackChainAbility::OnEscalate);
	HoldTask->ReadyForActivation();

	ReleaseTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, UNSGameplayTags::Event_ConfirmActionReleased, nullptr, false, true);
	ReleaseTask->EventReceived.AddDynamic(this, &UUNSAttackChainAbility::OnReleased);
	ReleaseTask->ReadyForActivation();
}

void UUNSAttackChainAbility::OnReleased(FGameplayEventData Payload)
{
	if (bResolved)
	{
		return;
	}
	bResolved = true;

	StopWatching();
	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
}

void UUNSAttackChainAbility::OnEscalate()
{
	if (bResolved)
	{
		return;
	}
	bResolved = true;

	StopWatching();

	const float ElapsedHold = GetWorld()->GetTimeSeconds() - PressTime;

	if (UUNSAbilitySystemComponent* ASC = Cast<UUNSAbilitySystemComponent>(
		CachedActorInfo ? CachedActorInfo->AbilitySystemComponent.Get() : nullptr))
	{
		ASC->RequestAttackEscalation(Family, ElapsedHold);
	}

	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
}

void UUNSAttackChainAbility::StopWatching()
{
	if (HoldTask)
	{
		HoldTask->EndTask();
		HoldTask = nullptr;
	}
	if (ReleaseTask)
	{
		ReleaseTask->EndTask();
		ReleaseTask = nullptr;
	}
}
