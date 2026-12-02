// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Abilities/Commons/UNSBaseAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "UNSGameplayTags.h"
#include "Systems/AbilitySystem/UNSAbilitySystemComponent.h"
#include "Systems/AbilitySystem/Effects/UNSBaseCooldownEffect.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

UUNSBaseAbility::UUNSBaseAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	ActivationBlockedTags.AddTag(UNSGameplayTags::State_Dead);
	ActivationBlockedTags.AddTag(UNSGameplayTags::State_Stunned);

	CooldownGameplayEffectClass = UUNSBaseCooldownEffect::StaticClass();
}

const FGameplayTagContainer* UUNSBaseAbility::GetCooldownTags() const
{
	FGameplayTagContainer* Tags = new FGameplayTagContainer();

	if (const FGameplayTagContainer* ParentTags = Super::GetCooldownTags())
	{
		Tags->AppendTags(*ParentTags);
	}

	if (CooldownTag.IsValid())
	{
		Tags->AddTag(CooldownTag);
	}

	return Tags;
}

void UUNSBaseAbility::ApplyCooldown(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const
{
	if (!CooldownGameplayEffectClass || CooldownDuration.GetValue() <= 0.f)
	{
		return;
	}

	FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(CooldownGameplayEffectClass, GetAbilityLevel());

	FGameplayEffectSpec* Spec = SpecHandle.Data.Get();

	if (!Spec)
	{
		return;
	}

	Spec->SetSetByCallerMagnitude(
		UNSGameplayTags::Cooldown,
		CooldownDuration.GetValue()
	);

	if (CooldownTag.IsValid())
	{
		Spec->DynamicGrantedTags.AddTag(CooldownTag);
	}

	ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, SpecHandle);
}

void UUNSBaseAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                              const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                              const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
	if (!ASC)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	AActor* Avatar = ActorInfo->AvatarActor.Get();
	if (!Avatar)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	// If a montage is configured, let it drive ability lifetime so the animation
	// gets to finish (and any anim notifies fire). Otherwise end immediately.
	if (IsValid(AbilityMontage))
	{
		PlayAbilityMontage(AbilityMontage);
		return;
	}

	Notify_AbilityStarted(UIEvent_AbilityStarted);
}

void UUNSBaseAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	StopAbilityMontage();
	Notify_AbilityEnded(UIEvent_AbilityEnded);
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UUNSBaseAbility::Notify_AbilityStarted(FGameplayTag EventTag)
{
	if (!EventTag.IsValid())
	{
		return;
	}

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		UUNSAbilitySystemComponent* CastedASC = Cast<UUNSAbilitySystemComponent>(ASC);
		FGameplayEventData Payload;
		
		Payload.EventTag = EventTag;
		Payload.Instigator = GetAvatarActorFromActorInfo();
		Payload.Target = GetAvatarActorFromActorInfo();
		Payload.OptionalObject = this;

		CastedASC->HandleAbilityActivated(Payload);
	}
}

void UUNSBaseAbility::Notify_AbilityEnded(FGameplayTag EventTag)
{
	if (!EventTag.IsValid())
	{
		return;
	}

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		UUNSAbilitySystemComponent* CastedASC = Cast<UUNSAbilitySystemComponent>(ASC);
		FGameplayEventData Payload;
		
		Payload.EventTag = EventTag;
		Payload.Instigator = GetAvatarActorFromActorInfo();
		Payload.Target = GetAvatarActorFromActorInfo();
		Payload.OptionalObject = this;

		CastedASC->HandleAbilityDeactivated(Payload);
	}
}

void UUNSBaseAbility::PlayAbilityMontage(UAnimMontage* Montage, float PlayRate, FName StartSection)
{
	if (!IsValid(Montage))
	{
		UE_LOG(LogTemp, Warning, TEXT("UUNSBaseAbility::PlayAbilityMontage — null montage on %s"),	*GetName());
		return;
	}

	// Cancel any previously running montage task. Null the member out *before* cancelling — if
	// ExternalCancel synchronously fires a callback that itself calls PlayAbilityMontage again
	// (e.g. a subclass reacting to OnMontageCancelled by immediately starting the next step),
	// that reentrant call must not have its freshly-assigned ActiveMontageTask clobbered back to
	// null once this call unwinds.
	if (UAbilityTask_PlayMontageAndWait* PreviousTask = ActiveMontageTask)
	{
		ActiveMontageTask = nullptr;
		PreviousTask->ExternalCancel();
	}

	// UAbilityTask_PlayMontageAndWait handles:
	//   - Playing montage on owned mesh
	//   - Replicating montage play to simulated proxies
	//   - Firing delegates on complete / blend out / interrupted / cancelled
	ActiveMontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		NAME_None,          // task instance name — none needed
		Montage,
		PlayRate,
		StartSection,
		true                // bStopWhenAbilityEnds
	);

	// Bind all four outcomes — route to virtual functions
	ActiveMontageTask->OnCompleted.AddDynamic(this, &UUNSBaseAbility::HandleMontageCompleted);
	ActiveMontageTask->OnInterrupted.AddDynamic(this, &UUNSBaseAbility::HandleMontageInterrupted);
	ActiveMontageTask->OnCancelled.AddDynamic(this, &UUNSBaseAbility::HandleMontageCancelled);
	ActiveMontageTask->OnBlendOut.AddDynamic(this, &UUNSBaseAbility::HandleMontageBlendOut);

	ActiveMontageTask->ReadyForActivation();
}

void UUNSBaseAbility::StopAbilityMontage()
{
	// Same reentrancy hazard as in PlayAbilityMontage — null first, cancel the local copy after.
	if (UAbilityTask_PlayMontageAndWait* PreviousTask = ActiveMontageTask)
	{
		ActiveMontageTask = nullptr;
		PreviousTask->ExternalCancel();
	}
}

void UUNSBaseAbility::HandleMontageCompleted()
{
	ActiveMontageTask = nullptr;
	OnMontageCompleted();
}

void UUNSBaseAbility::HandleMontageInterrupted()
{
	ActiveMontageTask = nullptr;
	OnMontageInterrupted();
}

void UUNSBaseAbility::HandleMontageCancelled()
{
	ActiveMontageTask = nullptr;
	OnMontageCancelled();
}

void UUNSBaseAbility::HandleMontageBlendOut()
{
	// BlendOut fires just before Completed for a normal playthrough.
	// Only null the task here so HandleMontageCompleted advances state exactly once.
	ActiveMontageTask = nullptr;
}
