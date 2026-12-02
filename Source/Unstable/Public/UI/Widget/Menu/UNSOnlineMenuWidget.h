// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "UNSOnlineMenuWidget.generated.h"

// Play Online sub-panel, pushed onto UI.Layer.Menu by UUNSMainMenuWidget::OpenPlayOnlinePanel.
// Host is a thin pass-through to UUNSSessionSubsystem. "Find Match" pushes WBP_SessionMenu
// (the session browser) on top, same push/pop shape as UUNSMainMenuWidget's own sub-panels.
UCLASS()
class UNSTABLE_API UUNSOnlineMenuWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	// Bind to a "Host" button. bIsPrivate comes from a public/private toggle in the WBP.
	UFUNCTION(BlueprintCallable, Category = "Play Online")
	void HostSession(bool bIsPrivate, int32 MaxPlayers = 2);

	// Bind to a "Find Match" button -- pushes the session browser panel.
	UFUNCTION(BlueprintCallable, Category = "Play Online")
	void OpenSessionMenuPanel();

	// Bind to a "Back" button
	UFUNCTION(BlueprintCallable, Category = "Play Online")
	void Back();

private:
	// Assign WBP_SessionMenu here
	UPROPERTY(EditDefaultsOnly, Category = "Play Online")
	TSubclassOf<UCommonActivatableWidget> SessionMenuPanelClass;

	void PushPanel(TSubclassOf<UCommonActivatableWidget> PanelClass);
};
