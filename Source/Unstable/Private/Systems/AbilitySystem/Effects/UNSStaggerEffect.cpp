// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Effects/UNSStaggerEffect.h"

#include "UNSGameplayTags.h"
#include "Systems/AbilitySystem/UNSAttributeSet.h"

UUNSStaggerEffect::UUNSStaggerEffect()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FScalableFloat(0.4f);

	CachedGrantedTags.AddTag(UNSGameplayTags::State_Staggered);

	// Override wins over any Multiply modifier (including the attacking movement GE)
	FGameplayModifierInfo Modifier;
	Modifier.Attribute = UUNSAttributeSet::GetMoveSpeedMultiplierAttribute();
	Modifier.ModifierOp = EGameplayModOp::Override;
	Modifier.ModifierMagnitude = FScalableFloat(0.4f);
	Modifiers.Add(Modifier);
}
