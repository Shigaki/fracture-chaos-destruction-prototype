// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Abilities/UNSDashAbility.h"

#include "AbilitySystemComponent.h"
#include "UNSGameplayTags.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "CMC/UNSMovementComponent.h"
#include "Systems/AbilitySystem/Effects/UNSBaseCooldownEffect.h"
#include "Systems/AbilitySystem/Effects/UNSInvulnerableEffect.h"

UUNSDashAbility::UUNSDashAbility()
{
    ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
    
    FGameplayTagContainer Tags;
    Tags.AddTag(UNSGameplayTags::Ability_Dash);
    Tags.AddTag(UNSGameplayTags::Input_Dash);

    SetAssetTags(Tags);

    ActivationOwnedTags.AddTag(UNSGameplayTags::State_Dashing);

    CancelAbilitiesWithTag.AddTag(UNSGameplayTags::Ability_LightAttack);
    CancelAbilitiesWithTag.AddTag(UNSGameplayTags::Ability_ChargedAttack);
    CancelAbilitiesWithTag.AddTag(UNSGameplayTags::Ability_ChargedHeavyAttack);
    CancelAbilitiesWithTag.AddTag(UNSGameplayTags::Ability_HitReact);
    CancelAbilitiesWithTag.AddTag(UNSGameplayTags::Ability_Heavy);

    DashEffect = UUNSInvulnerableEffect::StaticClass();

    ActivationBlockedTags.AddTag(UNSGameplayTags::State_Dashing);
    ActivationBlockedTags.AddTag(UNSGameplayTags::Cooldown_Dash);

    CooldownDuration = 2.f;
    CooldownTag = UNSGameplayTags::Cooldown_Dash;
}

void UUNSDashAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    const ACharacter* Character = Cast<ACharacter>(ActorInfo->AvatarActor.Get());
    UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();

    UUNSMovementComponent* CMC = Cast<UUNSMovementComponent>(Character->GetCharacterMovement());
    if (!IsValid(CMC))
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }
    
    /*FVector Input = Character->GetLastMovementInputVector();
    if (Input.IsNearlyZero())
    {
        Input = Character->GetActorForwardVector();
    }

    const FVector DashDirection = FVector(Input.X, Input.Y, 0.f).GetSafeNormal();

    CMC->StartDash(DashDirection);*/

    // Apply invulnerability
    if (IsValid(DashEffect))
    {
        const FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
        const FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(DashEffect, 1.f, Context);

        Spec.Data->SetDuration(InvulnerabilityDuration, true);

        InvulnerabilityHandle = ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
    }

    EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UUNSDashAbility::OnMontageCompleted()
{
    EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, false);
}

void UUNSDashAbility::OnMontageInterrupted()
{
    EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, true);
}

void UUNSDashAbility::EndAbility(
    const FGameplayAbilitySpecHandle Handle,
    const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo,
    bool bReplicateEndAbility,
    bool bWasCancelled)
{
    if (ACharacter* Character = Cast<ACharacter>(ActorInfo->AvatarActor.Get()))
    {
        if (bWasCancelled)
        {
            if (UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get())
            {
                ASC->RemoveActiveGameplayEffect(InvulnerabilityHandle);
            }
        }
    }

    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
