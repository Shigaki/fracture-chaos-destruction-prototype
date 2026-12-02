// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "UNSPlayLocalMenuWidget.generated.h"

// Play Local sub-panel, pushed onto UI.Layer.Menu by UUNSMainMenuWidget::OpenPlayLocalPanel.
// No online session is created for either option here.
UCLASS()
class UNSTABLE_API UUNSPlayLocalMenuWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	// Bind to a "Solo" button — standalone, single player, no splitscreen.
	UFUNCTION(BlueprintCallable, Category = "Play Local")
	void Solo();

	// Bind to a "Co-op" button — adds a second local (splitscreen) player before traveling.
	UFUNCTION(BlueprintCallable, Category = "Play Local")
	void Coop();

	// Bind to a "Back" button
	UFUNCTION(BlueprintCallable, Category = "Play Local")
	void Back();

private:
	// Map to travel to for both Solo and Co-op (e.g. L_Sandbox)
	UPROPERTY(EditDefaultsOnly, Category = "Play Local")
	FName DestinationMapName = FName(TEXT("L_Sandbox"));
};
