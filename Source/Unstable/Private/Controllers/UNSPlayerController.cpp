// Fill out your copyright notice in the Description page of Project Settings.

#include "Controllers/UNSPlayerController.h"

#include "Blueprint/UserWidget.h"
#include "Characters/UNSPlayerCharacter.h"
#include "Controllers/UNSCheatManager.h"
#include "Core/UNSGameMode.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "UI/Widget/UNSMainHUDWidget.h"
#include "UI/Widget/Menu/UNSPauseMenuWidget.h"
#include "UI/UNSUISubsystem.h"
#include "UNSGameplayTags.h"

AUNSPlayerController::AUNSPlayerController()
{
	CheatClass = UUNSCheatManager::StaticClass();
}

void AUNSPlayerController::Server_RequestSelectClass_Implementation(EUNSCharacterClass RequestedClass)
{
	AUNSGameMode* GM = GetWorld()->GetAuthGameMode<AUNSGameMode>();
	if (!IsValid(GM))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] GameMode is not valid"), *FString(__FUNCTION__));
		return;
	}

	GM->TryAssignCharacterClass(this, RequestedClass);
}

void AUNSPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Only the locally controlled client needs its own HUD instance
	if (!IsLocalController())
	{
		return;
	}

	OnPossessedPawnChanged.AddDynamic(this, &AUNSPlayerController::HandlePawnChanged);

	if (!IsValid(MainHUDWidgetClass))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] MainHUDWidgetClass is not assigned"), *FString(__FUNCTION__));
		return;
	}

	MainHUDWidget = CreateWidget<UUNSMainHUDWidget>(this, MainHUDWidgetClass);
	if (IsValid(MainHUDWidget))
	{
		MainHUDWidget->AddToViewport();
	}
}

void AUNSPlayerController::HandlePawnChanged(APawn* PreviousPawn, APawn* NewPawn)
{
	if (!IsValid(MainHUDWidget))
	{
		return;
	}

	MainHUDWidget->InitializeForPawn(Cast<AUNSPlayerCharacter>(NewPawn));
}

void AUNSPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	const ULocalPlayer* LocalPlayer = GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer
		? LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()
		: nullptr;
	if (IsValid(Subsystem) && IsValid(UIMappingContext))
	{
		Subsystem->AddMappingContext(UIMappingContext, 0);
	}

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent);
	if (IsValid(EIC) && IsValid(PauseAction))
	{
		EIC->BindAction(PauseAction, ETriggerEvent::Started, this, &AUNSPlayerController::TogglePauseMenu);
	}
}

void AUNSPlayerController::TogglePauseMenu(const FInputActionValue& Value)
{
	const ULocalPlayer* LocalPlayer = GetLocalPlayer();
	UUNSUISubsystem* UISubsystem = LocalPlayer ? LocalPlayer->GetSubsystem<UUNSUISubsystem>() : nullptr;
	if (!IsValid(UISubsystem))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] UUNSUISubsystem is not valid"), *FString(__FUNCTION__));
		return;
	}

	if (UISubsystem->GetActiveWidget(UNSGameplayTags::UI_Layer_Menu))
	{
		UISubsystem->PopWidgetFromLayer(UNSGameplayTags::UI_Layer_Menu);
		return;
	}

	if (!IsValid(PauseMenuWidgetClass))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] PauseMenuWidgetClass is not assigned"), *FString(__FUNCTION__));
		return;
	}

	UISubsystem->BP_PushWidgetToLayer(UNSGameplayTags::UI_Layer_Menu, PauseMenuWidgetClass);
}
