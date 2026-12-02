// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "UNSMainMenuWidget.generated.h"

// Top-level main menu screen. Pushed onto UI.Layer.Menu by AUNSMenuPlayerController::BeginPlay.
// Each "Open..." function pushes its sub-panel onto the same layer, on top of this widget,
// so UUNSUISubsystem's stack gives back-navigation for free.
UCLASS()
class UNSTABLE_API UUNSMainMenuWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	// Bind to a "Play Local" button in the Widget Designer's Event Graph
	UFUNCTION(BlueprintCallable, Category = "Main Menu")
	void OpenPlayLocalPanel();

	// Bind to a "Play Online" button
	UFUNCTION(BlueprintCallable, Category = "Main Menu")
	void OpenPlayOnlinePanel();

	// Bind to a "Settings" button
	UFUNCTION(BlueprintCallable, Category = "Main Menu")
	void OpenSettingsPanel();

	// Bind to an "Exit" button
	UFUNCTION(BlueprintCallable, Category = "Main Menu")
	void ExitGame();

private:
	// Assign WBP_PlayLocalMenu here
	UPROPERTY(EditDefaultsOnly, Category = "Main Menu")
	TSubclassOf<UCommonActivatableWidget> PlayLocalPanelClass;

	// Assign WBP_OnlineMenu here
	UPROPERTY(EditDefaultsOnly, Category = "Main Menu")
	TSubclassOf<UCommonActivatableWidget> PlayOnlinePanelClass;

	// Assign WBP_SettingsMenu here
	UPROPERTY(EditDefaultsOnly, Category = "Main Menu")
	TSubclassOf<UCommonActivatableWidget> SettingsPanelClass;

	void PushPanel(TSubclassOf<UCommonActivatableWidget> PanelClass);
};
