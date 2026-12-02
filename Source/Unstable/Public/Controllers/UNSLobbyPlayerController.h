// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "UNSLobbyPlayerController.generated.h"

class UUNSRootLayoutWidget;
class UUNSLobbyWidget;

// PlayerController for the pre-match lobby level. Creates the root layout and pushes the
// lobby widget onto UI.Layer.Menu -- same shape as AUNSMenuPlayerController, but this one
// runs on an actual multiplayer level, so BeginPlay fires once per connected client (each
// only builds its own local UI, guarded by IsLocalController()).
UCLASS()
class UNSTABLE_API AUNSLobbyPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	// Assign WBP_RootLayout here
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUNSRootLayoutWidget> RootLayoutWidgetClass;

	// Assign WBP_Lobby here
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUNSLobbyWidget> LobbyWidgetClass;

	UPROPERTY()
	TObjectPtr<UUNSRootLayoutWidget> RootLayoutWidget;
};
