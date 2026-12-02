// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "UNSPauseMenuWidget.generated.h"

// Pushed onto UI.Layer.Menu by AUNSPlayerController::TogglePauseMenu (Escape).
//
// Pause semantics: only the listen-server host's own local controller can actually freeze
// the shared world (PlayerController::SetPause -> AGameModeBase::AllowPausing already only
// permits standalone/listen-server net modes; we additionally gate on IsLocalController()
// so a remote client's controller never even sends the pause RPC). For a remote client this
// widget is a purely local overlay — the game keeps running for both players.
UCLASS()
class UNSTABLE_API UUNSPauseMenuWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	// Bind to a "Resume" button in the Widget Designer's Event Graph
	UFUNCTION(BlueprintCallable, Category = "Pause")
	void Resume();

	// Bind to a "Quit" button
	UFUNCTION(BlueprintCallable, Category = "Pause")
	void QuitToDesktop();

protected:
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;

private:
	void SetWorldPaused(bool bPause);
};
