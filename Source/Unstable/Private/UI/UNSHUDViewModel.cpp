// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/UNSHUDViewModel.h"

void UUNSHUDViewModel::UpdateHealth(float NewHealth, float NewMaxHealth)
{
	SetHealth(NewHealth);
	SetMaxHealth(NewMaxHealth);
	SetHealthPercent(NewMaxHealth > 0.f ? NewHealth / NewMaxHealth : 0.f);
}

void UUNSHUDViewModel::UpdateCooldown(float NewTimeRemaining, float NewTotalDuration)
{
	SetCooldownTimeRemaining(NewTimeRemaining);
	SetCooldownTotalDuration(NewTotalDuration);
	SetCooldownFraction(NewTotalDuration > 0.f ? NewTimeRemaining / NewTotalDuration : 0.f);
}
