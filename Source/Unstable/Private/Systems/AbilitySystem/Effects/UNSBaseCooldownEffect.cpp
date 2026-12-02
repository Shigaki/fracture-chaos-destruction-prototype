// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Effects/UNSBaseCooldownEffect.h"

#include "UNSGameplayTags.h"

UUNSBaseCooldownEffect::UUNSBaseCooldownEffect()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;

	FSetByCallerFloat SetByCaller;
	SetByCaller.DataTag = UNSGameplayTags::Cooldown;

	DurationMagnitude = FGameplayEffectModifierMagnitude(SetByCaller);

	CachedGrantedTags.AddTag(UNSGameplayTags::Cooldown_Default);
}
