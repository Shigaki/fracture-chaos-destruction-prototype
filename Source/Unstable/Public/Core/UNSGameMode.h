// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Core/UNSCharacterClass.h"
#include "UNSGameMode.generated.h"

class AUNSPlayerCharacter;
class AUNSPlayerController;

UCLASS()
class UNSTABLE_API AUNSGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AUNSGameMode();

	// Assign BP_Player_Warrior here in the Blueprint game mode
	UPROPERTY(EditDefaultsOnly, Category = "Character Classes")
	TSubclassOf<AUNSPlayerCharacter> WarriorClass;

	// Assign BP_Player_Mage here in the Blueprint game mode
	UPROPERTY(EditDefaultsOnly, Category = "Character Classes")
	TSubclassOf<AUNSPlayerCharacter> MageClass;

	// Called by AUNSEnemyCharacter::Die() on the server — checks the win condition
	void NotifyEnemyDied();

	// Called by AUNSPlayerCharacter::Die() on the server — checks the lose condition
	void NotifyPlayerDied();

	// Called by AUNSPlayerController::Server_RequestSelectClass (future character-select UI).
	// Authoritative — rejects duplicate picks (no two players may hold the same class) and
	// picks made after the match has left WaitingToStart.
	bool TryAssignCharacterClass(AUNSPlayerController* Requester, EUNSCharacterClass RequestedClass);

	// Host-only console command (SwapCharacterClasses) — swaps Warrior/Mage between the two
	// connected players' PlayerStates and respawns both pawns. Persistent: it mutates the
	// same authoritative SelectedClass used everywhere else, not a cosmetic pawn-only swap.
	void SwapCharacterClasses();

protected:
	// Reads the requester's AUNSPlayerState::SelectedClass first; falls back to the
	// UNS.CharacterClass CVar (SetCharacterClass cheat) for solo/dev testing.
	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

	// Blocks the engine's automatic login-time spawn until a class has been selected.
	virtual bool PlayerCanRestart_Implementation(APlayerController* Player) override;

	// Presets Warrior/Mage by join order (P1 = Warrior, P2 = Mage) before the engine's
	// default login flow attempts to spawn a pawn. Temporary stand-in for character-select UI.
	virtual void PostLogin(APlayerController* NewPlayer) override;

	virtual void BeginPlay() override;

private:
	// Solo/dev path only (SetCharacterClass CVar) — deferred one tick so AUNSEnemySpawner
	// actors have finished their own BeginPlay first. Skips character-select entirely.
	void StartMatchImmediately();

	// Called after every successful TryAssignCharacterClass — starts the match once every
	// connected player has a non-None SelectedClass.
	void CheckMatchReady();

	// Spawns/replaces NewPlayer's pawn to match their current AUNSPlayerState::SelectedClass,
	// destroying any existing pawn first. Used by both the initial pick and SwapCharacterClasses.
	void RespawnPlayerWithCurrentClass(APlayerController* PC);

	void CheckWinCondition();
	void CheckLoseCondition();
};
