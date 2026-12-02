// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Effects/UNSAttackingMovementEffect.h"

#include "Systems/AbilitySystem/UNSAttributeSet.h"

UUNSAttackingMovementEffect::UUNSAttackingMovementEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;

	FGameplayModifierInfo Modifier;
	Modifier.Attribute = UUNSAttributeSet::GetMoveSpeedMultiplierAttribute();
	Modifier.ModifierOp = EGameplayModOp::Multiplicitive;
	Modifier.ModifierMagnitude = FScalableFloat(0.5f);
	Modifiers.Add(Modifier);
}
