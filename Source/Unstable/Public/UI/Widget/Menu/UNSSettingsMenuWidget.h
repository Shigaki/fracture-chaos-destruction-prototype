// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "UNSSettingsMenuWidget.generated.h"

// Placeholder Settings screen, pushed onto UI.Layer.Menu by UUNSMainMenuWidget::OpenSettingsPanel.
// No settings content/persistence yet — establishes the navigation slot only.
UCLASS()
class UNSTABLE_API UUNSSettingsMenuWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	// Bind to a "Back" button
	UFUNCTION(BlueprintCallable, Category = "Settings")
	void Back();
};
