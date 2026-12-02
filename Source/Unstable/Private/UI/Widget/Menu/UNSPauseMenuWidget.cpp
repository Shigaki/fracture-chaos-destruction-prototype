// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widget/Menu/UNSPauseMenuWidget.h"

#include "Kismet/KismetSystemLibrary.h"
#include "UI/UNSUISubsystem.h"
#include "UNSGameplayTags.h"

void UUNSPauseMenuWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetWorldPaused(true);
}

void UUNSPauseMenuWidget::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();
	SetWorldPaused(false);
}

void UUNSPauseMenuWidget::Resume()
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

	// NativeOnDeactivated (and the pause-state flip) fires as a side effect of this removal
	UISubsystem->RemoveWidgetFromLayer(UNSGameplayTags::UI_Layer_Menu, this);
}

void UUNSPauseMenuWidget::QuitToDesktop()
{
	if (const APlayerController* PC = GetOwningPlayer())
	{
		UKismetSystemLibrary::QuitGame(this, const_cast<APlayerController*>(PC), EQuitPreference::Quit, false);
	}
}

void UUNSPauseMenuWidget::SetWorldPaused(bool bPause)
{
	APlayerController* PC = GetOwningPlayer();
	if (!IsValid(PC))
	{
		return;
	}

	// Only the listen-server host's own local controller may freeze the shared simulation.
	// A remote client's controller has no authority here, so this is skipped entirely —
	// their pause menu stays a local-only overlay and the game keeps running for everyone.
	if (PC->HasAuthority() && PC->IsLocalController())
	{
		PC->SetPause(bPause);
	}
}
