#include "UNSConsoleVariableManager.h"

TAutoConsoleVariable<bool> CVarChaosDestructionDebug(
	TEXT("UNS.Debug.ChaosDestruction"),
	false,
	TEXT("Enable Chaos Destruction debug."),
	ECVF_Cheat
);

TAutoConsoleVariable<bool> CVarCombatDebug(
	TEXT("UNS.Debug.Combat"),
	false,
	TEXT("Enable Combat debug."),
	ECVF_Cheat
);

TAutoConsoleVariable<FString> CVarCharacterClass(
	TEXT("UNS.CharacterClass"),
	TEXT(""),
	TEXT("Override spawned character class. Values: Warrior, Mage. Empty = use game mode default."),
	ECVF_Cheat
);
