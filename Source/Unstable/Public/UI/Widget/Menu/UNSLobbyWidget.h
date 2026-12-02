// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "UI/UNSLobbyViewModel.h"
#include "UNSLobbyWidget.generated.h"

// Pre-match waiting room, pushed onto UI.Layer.Menu by AUNSLobbyPlayerController::BeginPlay.
// Polls the connected player list while active and lets the host (and only the host) start
// the match, via UUNSSessionSubsystem::StartMatch.
UCLASS()
class UNSTABLE_API UUNSLobbyWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	// True only for the listen-server host's own local controller -- bind a Start Match
	// button's visibility to this in the Widget Designer.
	UFUNCTION(BlueprintPure, Category = "Lobby")
	bool IsHost() const;

	// Bind to a "Start Match" button (host only)
	UFUNCTION(BlueprintCallable, Category = "Lobby")
	void StartMatch();

	// Bind to a "Leave" button. Host: destroys the session then returns to the main menu.
	// Joined client: just disconnects back to the main menu.
	UFUNCTION(BlueprintCallable, Category = "Lobby")
	void LeaveLobby();

	// Exposed so the Widget Designer's Viewmodel panel can bind to this instance:
	// Add Viewmodel -> UUNSLobbyViewModel -> Creation Type "Property Path" -> LobbyViewModel.
	// PlayerListBox's Panel Widget Viewmodel Extension binds to LobbyViewModel.PlayerEntries
	// via View Bindings -> SetItems.
	UPROPERTY(BlueprintReadOnly, Category = "Viewmodel")
	TObjectPtr<UUNSLobbyViewModel> LobbyViewModel;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;

private:
	void RefreshPlayerList();

	UFUNCTION()
	void HandleDestroySessionComplete(bool bWasSuccessful);

	void ReturnToMainMenu();

	FTimerHandle PlayerListRefreshTimerHandle;

	// Persistent per-player row viewmodels, resized to match GameState->PlayerArray and
	// reused across refreshes so a name-only change doesn't churn PlayerListBox's rows --
	// only add/remove (a real join/leave) touches LobbyViewModel::PlayerEntries itself.
	UPROPERTY()
	TArray<TObjectPtr<UUNSLobbyPlayerEntryViewModel>> PlayerEntryViewModels;
};
