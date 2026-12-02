// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widget/Menu/UNSPlayLocalMenuWidget.h"

#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "UI/UNSUISubsystem.h"
#include "UNSGameplayTags.h"

void UUNSPlayLocalMenuWidget::Solo()
{
	UGameplayStatics::OpenLevel(this, DestinationMapName);
}

void UUNSPlayLocalMenuWidget::Back()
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

void UUNSPlayLocalMenuWidget::Coop()
{
	UGameInstance* GameInstance = GetGameInstance();
	if (!IsValid(GameInstance))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] GameInstance is not valid"), *FString(__FUNCTION__));
		return;
	}

	FString Error;
	if (!IsValid(GameInstance->CreateLocalPlayer(1, Error, true)))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to create second local player: %s"), *FString(__FUNCTION__), *Error);
		return;
	}

	UGameplayStatics::OpenLevel(this, DestinationMapName);
}
