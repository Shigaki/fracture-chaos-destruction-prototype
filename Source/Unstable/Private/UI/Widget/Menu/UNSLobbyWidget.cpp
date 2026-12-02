// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widget/Menu/UNSLobbyWidget.h"

#include "Engine/GameInstance.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "Systems/Session/UNSSessionSubsystem.h"
#include "TimerManager.h"

bool UUNSLobbyWidget::IsHost() const
{
	const APlayerController* PC = GetOwningPlayer();
	return IsValid(PC) && PC->HasAuthority() && PC->IsLocalController();
}

void UUNSLobbyWidget::StartMatch()
{
	UGameInstance* GameInstance = GetGameInstance();
	UUNSSessionSubsystem* SessionSubsystem = GameInstance ? GameInstance->GetSubsystem<UUNSSessionSubsystem>() : nullptr;
	if (!IsValid(SessionSubsystem))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] UUNSSessionSubsystem is not valid"), *FString(__FUNCTION__));
		return;
	}

	SessionSubsystem->StartMatch();
}

void UUNSLobbyWidget::LeaveLobby()
{
	if (!IsHost())
	{
		ReturnToMainMenu();
		return;
	}

	UGameInstance* GameInstance = GetGameInstance();
	UUNSSessionSubsystem* SessionSubsystem = GameInstance ? GameInstance->GetSubsystem<UUNSSessionSubsystem>() : nullptr;
	if (!IsValid(SessionSubsystem))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] UUNSSessionSubsystem is not valid"), *FString(__FUNCTION__));
		ReturnToMainMenu();
		return;
	}

	SessionSubsystem->OnDestroySessionComplete.AddUniqueDynamic(this, &UUNSLobbyWidget::HandleDestroySessionComplete);
	SessionSubsystem->DestroySession();
}

void UUNSLobbyWidget::HandleDestroySessionComplete(bool bWasSuccessful)
{
	if (!bWasSuccessful)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Session destroy failed, leaving anyway"), *FString(__FUNCTION__));
	}

	ReturnToMainMenu();
}

void UUNSLobbyWidget::ReturnToMainMenu()
{
	UGameplayStatics::OpenLevel(this, FName(TEXT("L_MainMenu")));
}

void UUNSLobbyWidget::NativeConstruct()
{
	// Must exist before Super::NativeConstruct() runs: that's what triggers the MVVM view
	// extension to resolve the "Property Path" viewmodel binding (Add Viewmodel -> Creation
	// Type "Property Path" -> LobbyViewModel) by reading this property. Creating it afterward
	// means MVVM always evaluates a null LobbyViewModel and the binding never gets re-resolved
	// later, so PlayerEntries updates silently never reach the widget.
	if (!IsValid(LobbyViewModel))
	{
		LobbyViewModel = NewObject<UUNSLobbyViewModel>(this);
	}

	Super::NativeConstruct();
}

void UUNSLobbyWidget::NativeOnActivated()
{
	Super::NativeOnActivated();

	RefreshPlayerList();

	UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] World is not valid"), *FString(__FUNCTION__));
		return;
	}

	World->GetTimerManager().SetTimer(PlayerListRefreshTimerHandle, this, &UUNSLobbyWidget::RefreshPlayerList, 1.0f, true);
}

void UUNSLobbyWidget::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();

	UWorld* World = GetWorld();
	if (IsValid(World))
	{
		World->GetTimerManager().ClearTimer(PlayerListRefreshTimerHandle);
	}
}

void UUNSLobbyWidget::RefreshPlayerList()
{
	if (!IsValid(LobbyViewModel))
	{
		return;
	}

	const AGameStateBase* GameState = GetWorld() ? GetWorld()->GetGameState() : nullptr;
	if (!IsValid(GameState))
	{
		return;
	}

	TArray<const APlayerState*> ConnectedPlayers;
	for (const APlayerState* PlayerState : GameState->PlayerArray)
	{
		if (IsValid(PlayerState))
		{
			ConnectedPlayers.Add(PlayerState);
		}
	}

	// Reuse existing row viewmodels by index -- only a genuine join/leave (count change)
	// needs to touch LobbyViewModel::PlayerEntries and trigger the panel extension's
	// add/remove. A name-only update flows through the row's own PlayerName field instead.
	const bool bCountChanged = ConnectedPlayers.Num() != PlayerEntryViewModels.Num();

	while (PlayerEntryViewModels.Num() < ConnectedPlayers.Num())
	{
		PlayerEntryViewModels.Add(NewObject<UUNSLobbyPlayerEntryViewModel>(this));
	}
	if (PlayerEntryViewModels.Num() > ConnectedPlayers.Num())
	{
		PlayerEntryViewModels.SetNum(ConnectedPlayers.Num());
	}

	for (int32 Index = 0; Index < ConnectedPlayers.Num(); ++Index)
	{
		PlayerEntryViewModels[Index]->SetPlayerName(FText::FromString(ConnectedPlayers[Index]->GetPlayerName()));
	}

	if (bCountChanged)
	{
		LobbyViewModel->SetPlayerEntries(PlayerEntryViewModels);
	}
}
