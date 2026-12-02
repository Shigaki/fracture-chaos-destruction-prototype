// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widget/Menu/UNSSessionMenuWidget.h"

#include "Engine/GameInstance.h"
#include "Systems/Session/UNSSessionSubsystem.h"
#include "UI/UNSUISubsystem.h"
#include "UNSGameplayTags.h"

void UUNSSessionMenuWidget::NativeConstruct()
{
	// Must exist before Super::NativeConstruct() runs: that's what triggers the MVVM view
	// extension to resolve the "Property Path" viewmodel binding by reading this property.
	// Creating it afterward means MVVM always evaluates a null SessionListViewModel and the
	// binding never gets re-resolved later, so SetSessionEntries() updates silently never
	// reach the widget (same bug as UUNSLobbyWidget::LobbyViewModel).
	if (!IsValid(SessionListViewModel))
	{
		SessionListViewModel = NewObject<UUNSSessionListViewModel>(this);
	}

	Super::NativeConstruct();

	UGameInstance* GameInstance = GetGameInstance();
	UUNSSessionSubsystem* SessionSubsystem = GameInstance ? GameInstance->GetSubsystem<UUNSSessionSubsystem>() : nullptr;
	if (!IsValid(SessionSubsystem))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] UUNSSessionSubsystem is not valid"), *FString(__FUNCTION__));
		return;
	}

	SessionSubsystem->OnFindSessionsComplete.AddDynamic(this, &UUNSSessionMenuWidget::HandleFindSessionsComplete);
}

void UUNSSessionMenuWidget::NativeOnActivated()
{
	Super::NativeOnActivated();

	RefreshSessionList();
}

void UUNSSessionMenuWidget::NativeDestruct()
{
	UGameInstance* GameInstance = GetGameInstance();
	UUNSSessionSubsystem* SessionSubsystem = GameInstance ? GameInstance->GetSubsystem<UUNSSessionSubsystem>() : nullptr;
	if (IsValid(SessionSubsystem))
	{
		SessionSubsystem->OnFindSessionsComplete.RemoveDynamic(this, &UUNSSessionMenuWidget::HandleFindSessionsComplete);
	}

	Super::NativeDestruct();
}

void UUNSSessionMenuWidget::RefreshSessionList()
{
	UGameInstance* GameInstance = GetGameInstance();
	UUNSSessionSubsystem* SessionSubsystem = GameInstance ? GameInstance->GetSubsystem<UUNSSessionSubsystem>() : nullptr;
	if (!IsValid(SessionSubsystem))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] UUNSSessionSubsystem is not valid"), *FString(__FUNCTION__));
		return;
	}

	SessionSubsystem->FindSessions();
}

void UUNSSessionMenuWidget::HandleFindSessionsComplete(bool bWasSuccessful)
{
	if (!IsValid(SessionListViewModel))
	{
		return;
	}

	if (!bWasSuccessful)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] FindSessions failed"), *FString(__FUNCTION__));
		SessionListViewModel->SetSessionEntries({});
		return;
	}

	UGameInstance* GameInstance = GetGameInstance();
	UUNSSessionSubsystem* SessionSubsystem = GameInstance ? GameInstance->GetSubsystem<UUNSSessionSubsystem>() : nullptr;
	if (!IsValid(SessionSubsystem))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] UUNSSessionSubsystem is not valid"), *FString(__FUNCTION__));
		return;
	}

	const TArray<FUNSSessionResult> Results = SessionSubsystem->GetSearchResults();

	TArray<TObjectPtr<UUNSSessionEntryViewModel>> NewEntries;
	NewEntries.Reserve(Results.Num());
	for (int32 Index = 0; Index < Results.Num(); ++Index)
	{
		UUNSSessionEntryViewModel* Entry = NewObject<UUNSSessionEntryViewModel>(this);
		Entry->SetFromSessionResult(Results[Index], Index);
		NewEntries.Add(Entry);
	}

	SessionListViewModel->SetSessionEntries(NewEntries);
}

void UUNSSessionMenuWidget::Back()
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
