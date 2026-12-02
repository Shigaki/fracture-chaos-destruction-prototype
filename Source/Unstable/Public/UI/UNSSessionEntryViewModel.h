// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "Systems/Session/UNSSessionSubsystem.h"
#include "UNSSessionEntryViewModel.generated.h"

// Per-row entry viewmodel for one found session, used as the Entry Viewmodel of
// WBP_OnlineMenu's session list Panel Widget Viewmodel Extension -- mirrors
// UUNSLobbyPlayerEntryViewModel's role for the lobby's player list.
UCLASS()
class UNSTABLE_API UUNSSessionEntryViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	// Sets all fields from one search result in a single call so bound widgets never see a
	// half-updated row. SessionIndex is what the row's Join button should pass back to
	// UUNSSessionSubsystem::JoinSessionByIndex.
	void SetFromSessionResult(const FUNSSessionResult& Result, int32 InSessionIndex);

	FText GetHostName() const { return HostName; }
	void SetHostName(const FText& InHostName) { UE_MVVM_SET_PROPERTY_VALUE(HostName, InHostName); }

	int32 GetCurrentPlayers() const { return CurrentPlayers; }
	void SetCurrentPlayers(int32 InCurrentPlayers) { UE_MVVM_SET_PROPERTY_VALUE(CurrentPlayers, InCurrentPlayers); }

	int32 GetMaxPlayers() const { return MaxPlayers; }
	void SetMaxPlayers(int32 InMaxPlayers) { UE_MVVM_SET_PROPERTY_VALUE(MaxPlayers, InMaxPlayers); }

	int32 GetPingInMs() const { return PingInMs; }
	void SetPingInMs(int32 InPingInMs) { UE_MVVM_SET_PROPERTY_VALUE(PingInMs, InPingInMs); }

	// Index into UUNSSessionSubsystem's current search results -- not FieldNotify, this is
	// fixed for the lifetime of the row (rows are rebuilt fresh on every Find, never mutated).
	UFUNCTION(BlueprintPure, Category = "Session")
	int32 GetSessionIndex() const { return SessionIndex; }

protected:
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Session")
	FText HostName;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Session")
	int32 CurrentPlayers = 0;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Session")
	int32 MaxPlayers = 0;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Session")
	int32 PingInMs = 0;

private:
	int32 SessionIndex = INDEX_NONE;
};
