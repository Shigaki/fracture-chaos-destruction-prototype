// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "UNSButtonBase.generated.h"

class UCommonTextBlock;

// Base for every menu button (WBP_MenuButton, WBP_PrimaryButton, WBP_SecondaryButton, etc.).
// Keeps ButtonLabel's text style in sync with the CommonButtonStyle assigned via the Style
// property, so no WBP has to manually override the label's font/color per Normal/Hovered/
// Pressed/Disabled state -- it always follows whatever the assigned UCommonButtonStyle defines.
UCLASS()
class UNSTABLE_API UUNSButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	// Sets ButtonLabel's text. Called automatically from ButtonText on construct/PreConstruct;
	// call directly at runtime for buttons whose label changes after creation.
	UFUNCTION(BlueprintCallable, Category = "Button")
	void SetButtonText(const FText& InText);

protected:
	virtual void NativeConstruct() override;
	virtual void NativePreConstruct() override;
	virtual void NativeOnCurrentTextStyleChanged() override;

private:
	void ApplyCurrentTextStyle();

	// Per-instance label text -- set in the Widget Designer's Details panel (Button category)
	// for each button instance, e.g. "Play Local", "Settings", "Back".
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Button", meta = (ExposeOnSpawn = true, AllowPrivateAccess = true))
	FText ButtonText;

	// Assign the label Text Block in the Widget Designer -- must be a Common Text
	// (UCommonTextBlock), named exactly "ButtonLabel" so BindWidgetOptional resolves.
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional, AllowPrivateAccess = true))
	TObjectPtr<UCommonTextBlock> ButtonLabel;
};
