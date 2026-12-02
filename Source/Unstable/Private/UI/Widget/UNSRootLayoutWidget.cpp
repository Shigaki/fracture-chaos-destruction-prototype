// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widget/UNSRootLayoutWidget.h"

#include "Widgets/CommonActivatableWidgetContainer.h"
#include "UI/UNSUISubsystem.h"
#include "UNSGameplayTags.h"

void UUNSRootLayoutWidget::NativeConstruct()
{
	Super::NativeConstruct();

	const ULocalPlayer* LocalPlayer = GetOwningLocalPlayer();
	UUNSUISubsystem* UISubsystem = LocalPlayer ? LocalPlayer->GetSubsystem<UUNSUISubsystem>() : nullptr;
	if (!IsValid(UISubsystem))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] UUNSUISubsystem is not valid"), *FString(__FUNCTION__));
		return;
	}

	if (IsValid(GameStack))
	{
		UISubsystem->RegisterLayer(UNSGameplayTags::UI_Layer_Game, GameStack);
	}

	if (IsValid(MenuStack))
	{
		UISubsystem->RegisterLayer(UNSGameplayTags::UI_Layer_Menu, MenuStack);
	}

	if (IsValid(ModalStack))
	{
		UISubsystem->RegisterLayer(UNSGameplayTags::UI_Layer_Modal, ModalStack);
	}
}
