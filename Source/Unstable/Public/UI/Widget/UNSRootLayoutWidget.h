// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "UNSRootLayoutWidget.generated.h"

class UCommonActivatableWidgetStack;

// Root, always-in-viewport layout widget. Owns one UCommonActivatableWidgetStack per UI
// layer (see UI.Layer.* tags in UNSGameplayTags.h) and registers each with UUNSUISubsystem
// so any other system can push/pop screens without holding a reference to this widget.
//
// In the Widget Designer, add child UCommonActivatableWidgetStack widgets named exactly
// "GameStack" / "MenuStack" / "ModalStack" (any subset — all optional) so BindWidget resolves.
UCLASS()
class UNSTABLE_API UUNSRootLayoutWidget : public UCommonUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	TObjectPtr<UCommonActivatableWidgetStack> GameStack;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	TObjectPtr<UCommonActivatableWidgetStack> MenuStack;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	TObjectPtr<UCommonActivatableWidgetStack> ModalStack;
};
