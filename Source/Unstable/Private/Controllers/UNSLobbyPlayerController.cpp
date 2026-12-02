// Fill out your copyright notice in the Description page of Project Settings.

#include "Controllers/UNSLobbyPlayerController.h"

#include "UI/Widget/Menu/UNSLobbyWidget.h"
#include "UI/Widget/UNSRootLayoutWidget.h"
#include "UI/UNSUISubsystem.h"
#include "UNSGameplayTags.h"

void AUNSLobbyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
	{
		return;
	}

	if (!IsValid(RootLayoutWidgetClass))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] RootLayoutWidgetClass is not assigned"), *FString(__FUNCTION__));
		return;
	}

	RootLayoutWidget = CreateWidget<UUNSRootLayoutWidget>(this, RootLayoutWidgetClass);
	if (!IsValid(RootLayoutWidget))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to create RootLayoutWidget"), *FString(__FUNCTION__));
		return;
	}

	RootLayoutWidget->AddToViewport();

	const ULocalPlayer* LocalPlayer = GetLocalPlayer();
	UUNSUISubsystem* UISubsystem = LocalPlayer ? LocalPlayer->GetSubsystem<UUNSUISubsystem>() : nullptr;
	if (!IsValid(UISubsystem))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] UUNSUISubsystem is not valid"), *FString(__FUNCTION__));
		return;
	}

	if (!IsValid(LobbyWidgetClass))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] LobbyWidgetClass is not assigned"), *FString(__FUNCTION__));
		return;
	}

	UISubsystem->BP_PushWidgetToLayer(UNSGameplayTags::UI_Layer_Menu, LobbyWidgetClass);
}
