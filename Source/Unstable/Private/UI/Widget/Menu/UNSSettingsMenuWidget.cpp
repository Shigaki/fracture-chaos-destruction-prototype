// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widget/Menu/UNSSettingsMenuWidget.h"

#include "UI/UNSUISubsystem.h"
#include "UNSGameplayTags.h"

void UUNSSettingsMenuWidget::Back()
{
	APlayerController* PC = GetOwningPlayer();
	if (!IsValid(PC))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Owning PlayerController is not valid"), *FString(__FUNCTION__));
		return;
	}

	const ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();
	UUNSUISubsystem* UISubsystem = LocalPlayer ? LocalPlayer->GetSubsystem<UUNSUISubsystem>() : nullptr;
	if (!IsValid(UISubsystem))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] UUNSUISubsystem is not valid"), *FString(__FUNCTION__));
		return;
	}

	UISubsystem->RemoveWidgetFromLayer(UNSGameplayTags::UI_Layer_Menu, this);
}
