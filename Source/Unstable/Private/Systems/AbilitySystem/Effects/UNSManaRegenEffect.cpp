// Fill out your copyright notice in the Description page of Project Settings.

#include "Systems/AbilitySystem/Effects/UNSManaRegenEffect.h"

#include "Systems/AbilitySystem/UNSAttributeSet.h"

UUNSManaRegenEffect::UUNSManaRegenEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;
	Period = FScalableFloat(1.0f);
	bExecutePeriodicEffectOnApplication = false;

	FGameplayModifierInfo Modifier;
	Modifier.Attribute = UUNSAttributeSet::GetManaAttribute();
	Modifier.ModifierOp = EGameplayModOp::Additive;
	Modifier.ModifierMagnitude = FScalableFloat(5.0f);
	Modifiers.Add(Modifier);
}
