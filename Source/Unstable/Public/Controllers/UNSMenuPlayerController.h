// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "UNSMenuPlayerController.generated.h"

class UUNSRootLayoutWidget;
class UUNSMainMenuWidget;

// PlayerController for the main menu level. Creates the root layout (WBP_RootLayout is never
// otherwise instantiated anywhere in this project) and pushes the main menu widget onto
// UI.Layer.Menu.
UCLASS()
class UNSTABLE_API AUNSMenuPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	// Assign WBP_RootLayout here
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUNSRootLayoutWidget> RootLayoutWidgetClass;

	// Assign WBP_MainMenu here
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUNSMainMenuWidget> MainMenuWidgetClass;

	UPROPERTY()
	TObjectPtr<UUNSRootLayoutWidget> RootLayoutWidget;
};
