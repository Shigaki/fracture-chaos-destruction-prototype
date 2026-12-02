// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Core/UNSCharacterClass.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "UNSPlayerController.generated.h"

class UUNSMainHUDWidget;
class UUNSPauseMenuWidget;
struct FInputActionValue;

UCLASS()
class UNSTABLE_API AUNSPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AUNSPlayerController();

	// Called from character-select UI. Validated server-side by AUNSGameMode —
	// rejected if the class is already taken or the match already started.
	UFUNCTION(Server, Reliable)
	void Server_RequestSelectClass(EUNSCharacterClass RequestedClass);

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	// Assign a WBP_MainHUD-derived class in BP_PlayerController's Class Defaults
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUNSMainHUDWidget> MainHUDWidgetClass;

	UPROPERTY()
	TObjectPtr<UUNSMainHUDWidget> MainHUDWidget;

	// Assign WBP_PauseMenu here
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUNSPauseMenuWidget> PauseMenuWidgetClass;

	// UI-level input (menus, not gameplay abilities) — kept on the controller since it must
	// keep working across pawn respawns/class swaps and even with no pawn possessed.
	UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
	TObjectPtr<UInputMappingContext> UIMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
	TObjectPtr<UInputAction> PauseAction;

	UFUNCTION()
	void HandlePawnChanged(APawn* PreviousPawn, APawn* NewPawn);

	void TogglePauseMenu(const FInputActionValue& Value); 
};
