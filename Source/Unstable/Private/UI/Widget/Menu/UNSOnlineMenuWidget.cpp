// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widget/Menu/UNSOnlineMenuWidget.h"

#include "Engine/GameInstance.h"
#include "Systems/Session/UNSSessionSubsystem.h"
#include "UI/UNSUISubsystem.h"
#include "UNSGameplayTags.h"

void UUNSOnlineMenuWidget::HostSession(bool bIsPrivate, int32 MaxPlayers)
{
	UGameInstance* GameInstance = GetGameInstance();
	UUNSSessionSubsystem* SessionSubsystem = GameInstance ? GameInstance->GetSubsystem<UUNSSessionSubsystem>() : nullptr;
	if (!IsValid(SessionSubsystem))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] UUNSSessionSubsystem is not valid"), *FString(__FUNCTION__));
		return;
	}

	SessionSubsystem->CreateSession(MaxPlayers, bIsPrivate);
}

void UUNSOnlineMenuWidget::OpenSessionMenuPanel()
{
	PushPanel(SessionMenuPanelClass);
}

void UUNSOnlineMenuWidget::Back()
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

void UUNSOnlineMenuWidget::PushPanel(TSubclassOf<UCommonActivatableWidget> PanelClass)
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
