// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Core/UNSCharacterClass.h"
#include "UNSPlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSelectedClassChanged, EUNSCharacterClass, NewClass);

UCLASS()
class UNSTABLE_API AUNSPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	// Broadcast on every client (and the server) when SelectedClass changes.
	// Bind character-select UI to this to show blocked/available frames.
	UPROPERTY(BlueprintAssignable, Category = "CharacterSelect")
	FOnSelectedClassChanged OnSelectedClassChanged;

	UFUNCTION(BlueprintPure, Category = "CharacterSelect")
	EUNSCharacterClass GetSelectedClass() const { return SelectedClass; }

	// Authority-only — call from AUNSGameMode::TryAssignCharacterClass after validating there's no duplicate.
	void SetSelectedClass(EUNSCharacterClass NewClass);

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
	UPROPERTY(ReplicatedUsing = OnRep_SelectedClass)
	EUNSCharacterClass SelectedClass = EUNSCharacterClass::None;

	UFUNCTION()
	void OnRep_SelectedClass();
};
