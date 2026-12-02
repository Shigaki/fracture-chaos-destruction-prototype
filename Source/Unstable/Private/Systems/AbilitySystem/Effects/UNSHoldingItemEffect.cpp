// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Effects/UNSHoldingItemEffect.h"

#include "UNSGameplayTags.h"

UUNSHoldingItemEffect::UUNSHoldingItemEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;

	CachedGrantedTags.AddTag(UNSGameplayTags::State_HoldingItem);
}
