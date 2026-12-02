// Fill out your copyright notice in the Description page of Project Settings.

#include "Systems/AbilitySystem/Effects/UNSChargingMovementEffect.h"

#include "Systems/AbilitySystem/UNSAttributeSet.h"

UUNSChargingMovementEffect::UUNSChargingMovementEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;

	FGameplayModifierInfo Modifier;
	Modifier.Attribute = UUNSAttributeSet::GetMoveSpeedMultiplierAttribute();
	Modifier.ModifierOp = EGameplayModOp::Multiplicitive;
	Modifier.ModifierMagnitude = FScalableFloat(0.0f);
	Modifiers.Add(Modifier);
}
