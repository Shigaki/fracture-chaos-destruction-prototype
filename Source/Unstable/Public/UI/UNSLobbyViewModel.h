// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "UI/UNSLobbyPlayerEntryViewModel.h"
#include "UNSLobbyViewModel.generated.h"

// MVVM viewmodel for WBP_Lobby. Owned/updated by UUNSLobbyWidget from a polled player-list
// refresh. PlayerEntries is bound to PlayerListBox's Panel Widget Viewmodel Extension
// (Entry Widget Class = WBP_LobbyPlayerRow, Entry Viewmodel = UUNSLobbyPlayerEntryViewModel)
// via View Bindings -> SetItems, so rows are added/removed automatically -- no event-graph
// rebuild code needed.
UCLASS()
class UNSTABLE_API UUNSLobbyViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	const TArray<TObjectPtr<UUNSLobbyPlayerEntryViewModel>>& GetPlayerEntries() const { return PlayerEntries; }
	void SetPlayerEntries(const TArray<TObjectPtr<UUNSLobbyPlayerEntryViewModel>>& InPlayerEntries) { UE_MVVM_SET_PROPERTY_VALUE(PlayerEntries, InPlayerEntries); }

protected:
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Lobby")
	TArray<TObjectPtr<UUNSLobbyPlayerEntryViewModel>> PlayerEntries;
};
