// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CheatManager.h"
#include "UNSCheatManager.generated.h"

// SetCharacterClass is registered as an FAutoConsoleCommand in UNSCheatManager.cpp
// so it works both before and during PIE. Add further UFUNCTION(Exec) cheats here.
UCLASS()
class UNSTABLE_API UUNSCheatManager : public UCheatManager
{
	GENERATED_BODY()

public:
	// TEMPORARY test cheat for the character-select lock system (Phase 1, pre-UI).
	// Each PIE client's console routes Exec functions to that client's own CheatManager/
	// PlayerController, so run this separately in each PIE window to test the duplicate-pick
	// rejection. Usage: SelectCharacterClass Warrior  /  SelectCharacterClass Mage
	UFUNCTION(Exec)
	void SelectCharacterClass(const FString& ClassName);
};
