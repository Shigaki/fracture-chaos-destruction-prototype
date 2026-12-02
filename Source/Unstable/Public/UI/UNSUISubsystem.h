// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "GameplayTagContainer.h"
#include "UNSUISubsystem.generated.h"

class UCommonActivatableWidgetStack;
class UCommonActivatableWidget;

// Per-client widget-stack manager. The root HUD/layout widget registers each named layer's
// UCommonActivatableWidgetStack here (see UI.Layer.* tags in UNSGameplayTags.h); anything
// else in the game (abilities, GameMode notifications, etc.) can then push/pop menus and
// modals onto a layer without holding a direct reference to the layout widget.
UCLASS()
class UNSTABLE_API UUNSUISubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

public:
	// Called once by the root layout widget for each layer it owns.
	UFUNCTION(BlueprintCallable, Category = "UI")
	void RegisterLayer(FGameplayTag LayerTag, UCommonActivatableWidgetStack* Stack);

	// C++ convenience — casts the pushed widget to the requested type.
	template <typename ActivatableWidgetT = UCommonActivatableWidget>
	ActivatableWidgetT* PushWidgetToLayer(FGameplayTag LayerTag, TSubclassOf<UCommonActivatableWidget> WidgetClass)
	{
		return Cast<ActivatableWidgetT>(PushWidgetToLayer_Internal(LayerTag, WidgetClass));
	}

	UFUNCTION(BlueprintCallable, Category = "UI", meta = (DeterminesOutputType = "WidgetClass", DisplayName = "Push Widget To Layer"))
	UCommonActivatableWidget* BP_PushWidgetToLayer(FGameplayTag LayerTag, TSubclassOf<UCommonActivatableWidget> WidgetClass);

	// Removes the currently active (top-of-stack) widget on the given layer, if any.
	UFUNCTION(BlueprintCallable, Category = "UI")
	void PopWidgetFromLayer(FGameplayTag LayerTag);

	// Removes a specific widget instance regardless of whether it's the active one.
	UFUNCTION(BlueprintCallable, Category = "UI")
	void RemoveWidgetFromLayer(FGameplayTag LayerTag, UCommonActivatableWidget* Widget);

	UFUNCTION(BlueprintPure, Category = "UI")
	UCommonActivatableWidget* GetActiveWidget(FGameplayTag LayerTag) const;

private:
	UCommonActivatableWidget* PushWidgetToLayer_Internal(FGameplayTag LayerTag, TSubclassOf<UCommonActivatableWidget> WidgetClass);

	// Any widget pushed onto UI.Layer.Menu or UI.Layer.Modal should capture mouse/UI input
	// while active. CommonUI only applies a widget's desired input config while that widget
	// (or a sibling) is still the leafmost active node — once the last one deactivates there's
	// no node left to restore the previous config, so we track it ourselves and drive
	// SetInputMode explicitly instead of relying on any single widget to do it.
	void BindInputCapture(FGameplayTag LayerTag, UCommonActivatableWidget* Widget);
	void HandleCapturingWidgetActivated(TWeakObjectPtr<UCommonActivatableWidget> Widget);
	void HandleCapturingWidgetDeactivated(TWeakObjectPtr<UCommonActivatableWidget> Widget);
	void UpdateInputMode();

	UPROPERTY()
	TMap<FGameplayTag, TObjectPtr<UCommonActivatableWidgetStack>> LayerStacks;

	int32 InputCapturingWidgetCount = 0;
};
