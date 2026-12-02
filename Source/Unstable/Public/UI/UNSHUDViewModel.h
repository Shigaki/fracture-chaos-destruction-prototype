// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "Core/UNSGameState.h"
#include "UNSHUDViewModel.generated.h"

// MVVM viewmodel for WBP_MainHUD. Owned/updated by UUNSMainHUDWidget from GAS attribute
// changes, cooldown polling, and AUNSGameState::OnMatchStateChanged — the widget itself
// should bind visuals to these fields via UMG View Bindings rather than event-graph code.
UCLASS()
class UNSTABLE_API UUNSHUDViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	// Sets Health/MaxHealth and recomputes HealthPercent in one call so bound widgets
	// never see a stale percent between the two field notifies.
	void UpdateHealth(float NewHealth, float NewMaxHealth);

	// Sets CooldownTimeRemaining/CooldownTotalDuration and recomputes CooldownFraction.
	void UpdateCooldown(float NewTimeRemaining, float NewTotalDuration);

	float GetHealth() const { return Health; }
	void SetHealth(float InHealth) { UE_MVVM_SET_PROPERTY_VALUE(Health, InHealth); }

	float GetMaxHealth() const { return MaxHealth; }
	void SetMaxHealth(float InMaxHealth) { UE_MVVM_SET_PROPERTY_VALUE(MaxHealth, InMaxHealth); }

	// 0-1, Health / MaxHealth
	float GetHealthPercent() const { return HealthPercent; }
	void SetHealthPercent(float InHealthPercent) { UE_MVVM_SET_PROPERTY_VALUE(HealthPercent, InHealthPercent); }

	float GetCooldownTimeRemaining() const { return CooldownTimeRemaining; }
	void SetCooldownTimeRemaining(float InTimeRemaining) { UE_MVVM_SET_PROPERTY_VALUE(CooldownTimeRemaining, InTimeRemaining); }

	float GetCooldownTotalDuration() const { return CooldownTotalDuration; }
	void SetCooldownTotalDuration(float InTotalDuration) { UE_MVVM_SET_PROPERTY_VALUE(CooldownTotalDuration, InTotalDuration); }

	// 0-1, CooldownTimeRemaining / CooldownTotalDuration. 0 when off cooldown.
	float GetCooldownFraction() const { return CooldownFraction; }
	void SetCooldownFraction(float InFraction) { UE_MVVM_SET_PROPERTY_VALUE(CooldownFraction, InFraction); }

	EUNSMatchState GetMatchState() const { return MatchState; }
	void SetMatchState(EUNSMatchState InMatchState) { UE_MVVM_SET_PROPERTY_VALUE(MatchState, InMatchState); }

protected:
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "HUD")
	float Health = 0.f;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "HUD")
	float MaxHealth = 0.f;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "HUD")
	float HealthPercent = 0.f;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "HUD")
	float CooldownTimeRemaining = 0.f;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "HUD")
	float CooldownTotalDuration = 0.f;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "HUD")
	float CooldownFraction = 0.f;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "HUD")
	EUNSMatchState MatchState = EUNSMatchState::WaitingToStart;
};
