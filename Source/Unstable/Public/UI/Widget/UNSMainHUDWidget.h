// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "Core/UNSGameState.h"
#include "UI/UNSHUDViewModel.h"
#include "UNSMainHUDWidget.generated.h"

class AUNSPlayerCharacter;
class UAbilitySystemComponent;
struct FOnAttributeChangeData;

UCLASS()
class UNSTABLE_API UUNSMainHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UUNSMainHUDWidget(const FObjectInitializer& ObjectInitializer);

	// Called by AUNSPlayerController whenever the owning player's pawn changes (initial
	// spawn after character-select, or a class swap/respawn). Rebinds health/cooldown watch.
	void InitializeForPawn(AUNSPlayerCharacter* Pawn);

	// Exposed so the Widget Designer's Viewmodel panel can bind to this instance:
	// Add Viewmodel -> UUNSHUDViewModel -> Creation Type "Property Path" -> HUDViewModel.
	// Bind visual elements to its fields via View Bindings rather than event-graph code.
	UPROPERTY(BlueprintReadOnly, Category = "Viewmodel")
	TObjectPtr<UUNSHUDViewModel> HUDViewModel;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	// Gameplay tag of the cooldown to display. Defaults to Cooldown_Attack_Light (the shared
	// light-attack cooldown for both Warrior and Mage) in the constructor.
	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	FGameplayTag WatchedCooldownTag;

	// GAS has no change-delegate for effect-duration-remaining, so this is polled instead.
	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	float CooldownPollInterval = 0.1f;

private:
	void HandleHealthChanged(const FOnAttributeChangeData& Data);
	void HandleMaxHealthChanged(const FOnAttributeChangeData& Data);

	UFUNCTION()
	void HandleMatchStateChanged(EUNSMatchState NewState);

	void PollCooldown();
	void UnbindCurrentASC();

	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> BoundASC;

	FDelegateHandle HealthChangedHandle;
	FDelegateHandle MaxHealthChangedHandle;

	FTimerHandle CooldownPollTimer;
};
