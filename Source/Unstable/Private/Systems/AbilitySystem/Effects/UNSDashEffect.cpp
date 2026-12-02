// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Effects/UNSDashEffect.h"

#include "UNSGameplayTags.h"

UUNSDashEffect::UUNSDashEffect()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;

	CachedGrantedTags.AddTag(UNSGameplayTags::State_Invulnerable);
}
