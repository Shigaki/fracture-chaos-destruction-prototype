// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widget/UNSDamageNumberWidget.h"

#include "Components/TextBlock.h"

void UUNSDamageNumberWidget::SetDamageInfo(const float Amount, const EUNSDamageType DamageType)
{
	if (!IsValid(DamageText))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] DamageText binding is missing — add a TextBlock named DamageText to WBP_DamageNumber"), *FString(__FUNCTION__));
		return;
	}

	DamageText->SetText(FText::FromString(FString::FromInt(FMath::RoundToInt(Amount))));

	FLinearColor Color = FLinearColor::White;
	int32 FontSize = 24;

	switch (DamageType)
	{
	case EUNSDamageType::Critical:
		Color = FLinearColor(1.f, 0.5f, 0.f);
		FontSize = 36;
		break;
	case EUNSDamageType::Burning:
		Color = FLinearColor(1.f, 0.2f, 0.f);
		FontSize = 20;
		break;
	case EUNSDamageType::Bleeding:
		Color = FLinearColor(0.6f, 0.f, 0.f);
		FontSize = 20;
		break;
	case EUNSDamageType::Poisoned:
		Color = FLinearColor(0.2f, 0.8f, 0.1f);
		FontSize = 20;
		break;
	case EUNSDamageType::Chilled:
		Color = FLinearColor(0.4f, 0.7f, 1.f);
		FontSize = 20;
		break;
	case EUNSDamageType::Frozen:
		Color = FLinearColor(0.2f, 0.9f, 1.f);
		FontSize = 20;
		break;
	default:
		break;
	}

	DamageText->SetColorAndOpacity(FSlateColor(Color));

	FSlateFontInfo FontInfo = DamageText->GetFont();
	FontInfo.Size = FontSize;
	DamageText->SetFont(FontInfo);

	PlayDamageAnimation();
}
