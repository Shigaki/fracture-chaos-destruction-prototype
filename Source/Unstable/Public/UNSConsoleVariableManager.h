#pragma once

#include "CoreMinimal.h"
#include "HAL/IConsoleManager.h"

extern TAutoConsoleVariable<bool> CVarChaosDestructionDebug;

extern TAutoConsoleVariable<bool> CVarCombatDebug;

// Set via console: SetCharacterClass Warrior  /  SetCharacterClass Mage
// Read by AUNSGameMode to pick the spawn class. Persists for the editor session.
extern TAutoConsoleVariable<FString> CVarCharacterClass;
