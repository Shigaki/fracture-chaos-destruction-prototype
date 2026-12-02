// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "UNSLobbyPlayerEntryViewModel.generated.h"

// Per-row entry viewmodel for one connected player, used as the Entry Viewmodel of
// WBP_Lobby's PlayerListBox Panel Widget Viewmodel Extension. One instance per row --
// UUNSLobbyViewModel::PlayerEntries is the TArray<UUNSLobbyPlayerEntryViewModel*> that
// extension binds to.
UCLASS()
class UNSTABLE_API UUNSLobbyPlayerEntryViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	FText GetPlayerName() const { return PlayerName; }
	void SetPlayerName(const FText& InPlayerName) { UE_MVVM_SET_PROPERTY_VALUE(PlayerName, InPlayerName); }

protected:
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Lobby")
	FText PlayerName;
};
