// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "UI/UNSSessionListViewModel.h"
#include "UNSSessionMenuWidget.generated.h"

// Session browser sub-panel, pushed onto UI.Layer.Menu by UUNSOnlineMenuWidget::OpenJoinPanel.
// SessionListViewModel is rebuilt from GetSearchResults() whenever OnFindSessionsComplete
// fires (including an automatic refresh the moment this panel activates) -- bind the session
// list's Panel Widget Viewmodel Extension to it via View Bindings, same pattern as WBP_Lobby's
// player list. A row's own Join button should call UUNSSessionSubsystem::JoinSessionByIndex
// directly (Get Game Instance -> Get Subsystem) using its entry viewmodel's SessionIndex.
UCLASS()
class UNSTABLE_API UUNSSessionMenuWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	// Bind to a "Refresh" button
	UFUNCTION(BlueprintCallable, Category = "Join")
	void RefreshSessionList();

	// Bind to a "Back" button
	UFUNCTION(BlueprintCallable, Category = "Join")
	void Back();

	// Exposed so the Widget Designer's Viewmodel panel can bind to this instance:
	// Add Viewmodel -> UUNSSessionListViewModel -> Creation Type "Property Path" ->
	// SessionListViewModel.
	UPROPERTY(BlueprintReadOnly, Category = "Viewmodel")
	TObjectPtr<UUNSSessionListViewModel> SessionListViewModel;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeOnActivated() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void HandleFindSessionsComplete(bool bWasSuccessful);
};
