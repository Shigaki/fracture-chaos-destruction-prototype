// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widget/UNSButtonBase.h"

#include "CommonTextBlock.h"

void UUNSButtonBase::NativeConstruct()
{
	Super::NativeConstruct();

	ApplyCurrentTextStyle();
}

void UUNSButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();

	SetButtonText(ButtonText);
}

void UUNSButtonBase::NativeOnCurrentTextStyleChanged()
{
	Super::NativeOnCurrentTextStyleChanged();

	ApplyCurrentTextStyle();
}

void UUNSButtonBase::SetButtonText(const FText& InText)
{
	ButtonText = InText;

	if (!IsValid(ButtonLabel))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] ButtonLabel is not valid"), *FString(__FUNCTION__));
		return;
	}

	ButtonLabel->SetText(ButtonText);
}

void UUNSButtonBase::ApplyCurrentTextStyle()
{
	if (!IsValid(ButtonLabel))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] ButtonLabel is not valid"), *FString(__FUNCTION__));
		return;
	}

	ButtonLabel->SetStyle(GetCurrentTextStyleClass());
}
