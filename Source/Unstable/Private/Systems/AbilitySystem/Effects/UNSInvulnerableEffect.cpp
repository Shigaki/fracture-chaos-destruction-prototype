// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Effects/UNSInvulnerableEffect.h"

#include "UNSGameplayTags.h"

UUNSInvulnerableEffect::UUNSInvulnerableEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;

	CachedGrantedTags.AddTag(UNSGameplayTags::State_Invulnerable);
}
