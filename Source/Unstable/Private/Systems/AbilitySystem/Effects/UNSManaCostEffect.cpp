// Fill out your copyright notice in the Description page of Project Settings.

#include "Systems/AbilitySystem/Effects/UNSManaCostEffect.h"

#include "UNSGameplayTags.h"
#include "Systems/AbilitySystem/UNSAttributeSet.h"

UUNSManaCostEffect::UUNSManaCostEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	FSetByCallerFloat SetByCallerFloat;
	SetByCallerFloat.DataTag = UNSGameplayTags::Data_ManaCost;

	FGameplayModifierInfo Modifier;
	Modifier.Attribute = UUNSAttributeSet::GetManaAttribute();
	Modifier.ModifierOp = EGameplayModOp::Additive;
	Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(SetByCallerFloat);
	Modifiers.Add(Modifier);
}
