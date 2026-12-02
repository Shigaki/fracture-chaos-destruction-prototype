// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/UNSAttributeSet.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"
#include "Characters/UNSCharacter.h"
#include "UI/UNSDamageNumberActor.h"
#include "UNSGameplayTags.h"

UUNSAttributeSet::UUNSAttributeSet()
{
}

void UUNSAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	else if (Attribute == GetMaxHealthAttribute())
	{
		NewValue = FMath::Max(NewValue, 1.f);
	}
	else if (Attribute == GetMoveSpeedAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, 1500.f);
	}
	else if (Attribute == GetMoveSpeedMultiplierAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, 2.f);
	}
	else if (Attribute == GetManaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxMana());
	}
	else if (Attribute == GetMaxManaAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.f);
	}
}

void UUNSAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);

	if (const FGameplayAbilityActorInfo* ActorInfo = GetActorInfo())
	{
		if (Attribute == GetMoveSpeedMultiplierAttribute())
		{
			if (UCharacterMovementComponent* CMC = Cast<UCharacterMovementComponent>(ActorInfo->MovementComponent))
			{
				CMC->MaxWalkSpeed = GetMoveSpeed() * NewValue;
			}
		}
	}
}

void UUNSAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetDamageAttribute())
	{
		float Applied = GetDamage();
		SetDamage(0.f);

		// Detect status effect type from GE asset tags
		FGameplayTagContainer SpecTags;
		Data.EffectSpec.GetAllAssetTags(SpecTags);

		EUNSDamageType DamageType = EUNSDamageType::Normal;
		if      (SpecTags.HasTagExact(UNSGameplayTags::Damage_Type_Burning))  DamageType = EUNSDamageType::Burning;
		else if (SpecTags.HasTagExact(UNSGameplayTags::Damage_Type_Bleeding)) DamageType = EUNSDamageType::Bleeding;
		else if (SpecTags.HasTagExact(UNSGameplayTags::Damage_Type_Poisoned)) DamageType = EUNSDamageType::Poisoned;
		else if (SpecTags.HasTagExact(UNSGameplayTags::Damage_Type_Chilled))  DamageType = EUNSDamageType::Chilled;
		else if (SpecTags.HasTagExact(UNSGameplayTags::Damage_Type_Frozen))   DamageType = EUNSDamageType::Frozen;

		// Roll crit using the SOURCE character's CritChance, not the target's
		float SourceCritChance = 0.f;
		float SourceCritMultiplier = 2.f;
		if (const UAbilitySystemComponent* SourceASC = Data.EffectSpec.GetEffectContext().GetInstigatorAbilitySystemComponent())
		{
			if (const UUNSAttributeSet* SourceAttribs = SourceASC->GetSet<UUNSAttributeSet>())
			{
				SourceCritChance = SourceAttribs->GetCritChance();
				SourceCritMultiplier = SourceAttribs->GetCritMultiplier();
			}
		}

		if (DamageType == EUNSDamageType::Normal && FMath::FRand() < SourceCritChance)
		{
			Applied *= SourceCritMultiplier;
			DamageType = EUNSDamageType::Critical;
		}

		SetHealth(FMath::Max(GetHealth() - Applied, 0.f));

		// Determine spawn location from hit result or fall back to avatar position
		AActor* AvatarActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
		FVector SpawnLocation = IsValid(AvatarActor)
			? AvatarActor->GetActorLocation() + FVector(0.f, 0.f, 90.f)
			: FVector::ZeroVector;

		const FHitResult* Hit = Data.EffectSpec.GetEffectContext().GetHitResult();
		if (Hit && !Hit->Location.IsNearlyZero())
		{
			SpawnLocation = Hit->Location;
		}

		// Small jitter prevents stacking on rapid hits
		SpawnLocation += FVector(FMath::RandRange(-20.f, 20.f), FMath::RandRange(-20.f, 20.f), 0.f);

		if (AUNSCharacter* Char = Cast<AUNSCharacter>(AvatarActor))
		{
			Char->Multicast_ShowDamageNumber(Applied, SpawnLocation, DamageType);
		}

		// Hit reactions, hitstop, and knockback — only on direct hits (not DoT ticks)
		const bool bHeavyHit = SpecTags.HasTagExact(UNSGameplayTags::Impact_Heavy);
		const bool bLightHit = SpecTags.HasTagExact(UNSGameplayTags::Impact_Light);

		if ((bHeavyHit || bLightHit) && GetHealth() > 0.f)
		{
			// Trigger hit react ability on target via gameplay event
			const FGameplayTag ReactTag = bHeavyHit
				? UNSGameplayTags::Event_HitReact_Heavy
				: UNSGameplayTags::Event_HitReact_Light;

			FGameplayEventData ReactPayload;
			ReactPayload.EventTag   = ReactTag;
			ReactPayload.Instigator = Data.EffectSpec.GetEffectContext().GetInstigator();
			ReactPayload.Target     = AvatarActor;
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(AvatarActor, ReactTag, ReactPayload);

			// Hitstop — brief time dilation freeze on both target and attacker
			const float HitstopDuration = bHeavyHit ? 0.083f : 0.05f;
			if (AUNSCharacter* TargetChar = Cast<AUNSCharacter>(AvatarActor))
			{
				TargetChar->Multicast_TriggerHitstop(HitstopDuration);
			}
			if (AUNSCharacter* AttackerChar = Cast<AUNSCharacter>(Data.EffectSpec.GetEffectContext().GetInstigator()))
			{
				AttackerChar->Multicast_TriggerHitstop(HitstopDuration);
			}

			// Knockback — heavy hits only
			if (bHeavyHit)
			{
				AActor* Instigator = Data.EffectSpec.GetEffectContext().GetInstigator();
				if (IsValid(Instigator) && IsValid(AvatarActor))
				{
					FVector Dir = AvatarActor->GetActorLocation() - Instigator->GetActorLocation();
					Dir.Z = 0.f;
					Dir = Dir.GetSafeNormal() + FVector(0.f, 0.f, 0.3f);
					Dir.Normalize();
					if (ACharacter* TargetChar = Cast<ACharacter>(AvatarActor))
					{
						TargetChar->LaunchCharacter(Dir * DefaultKnockbackSpeed, true, false);
					}
				}
			}
		}
	}
}

void UUNSAttributeSet::PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const
{
	Super::PreAttributeBaseChange(Attribute, NewValue);
}

void UUNSAttributeSet::PostAttributeBaseChange(const FGameplayAttribute& Attribute, float OldValue,
                                               float NewValue) const
{
	Super::PostAttributeBaseChange(Attribute, OldValue, NewValue);
}

void UUNSAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UUNSAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUNSAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUNSAttributeSet, MoveSpeed, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUNSAttributeSet, MoveSpeedMultiplier, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUNSAttributeSet, Mana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUNSAttributeSet, MaxMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUNSAttributeSet, CritChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUNSAttributeSet, CritMultiplier, COND_None, REPNOTIFY_Always);
}

void UUNSAttributeSet::OnRep_Health(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUNSAttributeSet, Health, OldValue);

}

void UUNSAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUNSAttributeSet, MaxHealth, OldValue);
}

void UUNSAttributeSet::OnRep_MoveSpeed(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUNSAttributeSet, MoveSpeed, OldValue);
}

void UUNSAttributeSet::OnRep_MoveSpeedMultiplier(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUNSAttributeSet, MoveSpeedMultiplier, OldValue);
}

void UUNSAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUNSAttributeSet, Mana, OldValue);
}

void UUNSAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUNSAttributeSet, MaxMana, OldValue);
}

void UUNSAttributeSet::OnRep_CritChance(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUNSAttributeSet, CritChance, OldValue);
}

void UUNSAttributeSet::OnRep_CritMultiplier(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUNSAttributeSet, CritMultiplier, OldValue);
}
