// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Effects/UNSDefaultAttributesEffect.h"

#include "Systems/AbilitySystem/UNSAttributeSet.h"

UUNSDefaultAttributesEffect::UUNSDefaultAttributesEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	auto AddOverride = [&](const FGameplayAttribute& Attr, const float Value)
	{
		FGameplayModifierInfo Mod;
		Mod.Attribute = Attr;
		Mod.ModifierOp = EGameplayModOp::Override;
		Mod.ModifierMagnitude = FScalableFloat(Value);
		Modifiers.Add(Mod);
	};

	AddOverride(UUNSAttributeSet::GetMaxHealthAttribute(), 100.f);
	AddOverride(UUNSAttributeSet::GetHealthAttribute(), 100.f);
	AddOverride(UUNSAttributeSet::GetMoveSpeedAttribute(), 600.f);
	AddOverride(UUNSAttributeSet::GetMoveSpeedMultiplierAttribute(), 1.f);
	AddOverride(UUNSAttributeSet::GetMaxManaAttribute(), 100.f);
	AddOverride(UUNSAttributeSet::GetManaAttribute(), 100.f);
}
