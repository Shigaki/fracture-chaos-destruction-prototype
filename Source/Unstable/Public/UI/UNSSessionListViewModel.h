// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "UI/UNSSessionEntryViewModel.h"
#include "UNSSessionListViewModel.generated.h"

// MVVM viewmodel for WBP_OnlineMenu. Owned/updated by UUNSOnlineMenuWidget after
// OnFindSessionsComplete fires. SessionEntries is bound to the session list's Panel Widget
// Viewmodel Extension via View Bindings -> SetItems, same pattern as UUNSLobbyViewModel.
UCLASS()
class UNSTABLE_API UUNSSessionListViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	const TArray<TObjectPtr<UUNSSessionEntryViewModel>>& GetSessionEntries() const { return SessionEntries; }
	void SetSessionEntries(const TArray<TObjectPtr<UUNSSessionEntryViewModel>>& InSessionEntries) { UE_MVVM_SET_PROPERTY_VALUE(SessionEntries, InSessionEntries); }

protected:
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Session")
	TArray<TObjectPtr<UUNSSessionEntryViewModel>> SessionEntries;
};
