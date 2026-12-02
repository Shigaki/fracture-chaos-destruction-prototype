// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widget/Menu/UNSMainMenuWidget.h"

#include "Kismet/KismetSystemLibrary.h"
#include "UI/UNSUISubsystem.h"
#include "UNSGameplayTags.h"

void UUNSMainMenuWidget::OpenPlayLocalPanel()
{
	PushPanel(PlayLocalPanelClass);
}

void UUNSMainMenuWidget::OpenPlayOnlinePanel()
{
	PushPanel(PlayOnlinePanelClass);
}

void UUNSMainMenuWidget::OpenSettingsPanel()
{
	PushPanel(SettingsPanelClass);
}

void UUNSMainMenuWidget::ExitGame()
{
	if (const APlayerController* PC = GetOwningPlayer())
	{
		UKismetSystemLibrary::QuitGame(this, const_cast<APlayerController*>(PC), EQuitPreference::Quit, false);
	}
}

void UUNSMainMenuWidget::PushPanel(TSubclassOf<UCommonActivatableWidget> PanelClass)
{
	if (!IsValid(PanelClass))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Panel class is not assigned"), *FString(__FUNCTION__));
		return;
	}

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

	UISubsystem->BP_PushWidgetToLayer(UNSGameplayTags::UI_Layer_Menu, PanelClass);
}
