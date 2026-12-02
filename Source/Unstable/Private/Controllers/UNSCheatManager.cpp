// Fill out your copyright notice in the Description page of Project Settings.

#include "Controllers/UNSCheatManager.h"

#include "UNSConsoleVariableManager.h"
#include "Characters/UNSPlayerCharacter.h"
#include "Controllers/UNSPlayerController.h"
#include "Core/UNSGameMode.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

void UUNSCheatManager::SelectCharacterClass(const FString& ClassName)
{
	AUNSPlayerController* PC = Cast<AUNSPlayerController>(GetOuterAPlayerController());
	if (!IsValid(PC))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Owning PlayerController is not a valid AUNSPlayerController"), *FString(__FUNCTION__));
		return;
	}

	EUNSCharacterClass RequestedClass;
	if (ClassName.Equals(TEXT("Warrior"), ESearchCase::IgnoreCase))
	{
		RequestedClass = EUNSCharacterClass::Warrior;
	}
	else if (ClassName.Equals(TEXT("Mage"), ESearchCase::IgnoreCase))
	{
		RequestedClass = EUNSCharacterClass::Mage;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("SelectCharacterClass: Unknown class '%s'. Valid: Warrior, Mage"), *ClassName);
		return;
	}

	PC->Server_RequestSelectClass(RequestedClass);
}

// Always-available console command — works before PIE (CVar only) and during PIE (CVar + runtime swap).
// Usage: SetCharacterClass Warrior  /  SetCharacterClass Mage
static FAutoConsoleCommand CmdSetCharacterClass(
	TEXT("SetCharacterClass"),
	TEXT("Switch player character class. Persists via UNS.CharacterClass CVar. Swaps pawn immediately if in PIE."),
	FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
	{
		if (Args.IsEmpty())
		{
			UE_LOG(LogTemp, Warning, TEXT("SetCharacterClass: Usage: SetCharacterClass [Warrior|Mage]"));
			return;
		}

		const FString& ClassName = Args[0];
		const bool bMage    = ClassName.Equals(TEXT("Mage"),    ESearchCase::IgnoreCase);
		const bool bWarrior = ClassName.Equals(TEXT("Warrior"), ESearchCase::IgnoreCase);

		if (!bMage && !bWarrior)
		{
			UE_LOG(LogTemp, Warning, TEXT("SetCharacterClass: Unknown class '%s'. Valid: Warrior, Mage"), *ClassName);
			return;
		}

		// Always update the CVar — game mode reads it on next pawn spawn / PIE start
		CVarCharacterClass->Set(*ClassName, ECVF_SetByConsole);
		UE_LOG(LogTemp, Log, TEXT("SetCharacterClass: UNS.CharacterClass set to '%s'"), *ClassName);

		// Find an active game world — absent before PIE, present during PIE or standalone
		UWorld* GameWorld = nullptr;
		if (GEngine)
		{
			for (const FWorldContext& Ctx : GEngine->GetWorldContexts())
			{
				if (Ctx.WorldType == EWorldType::PIE || Ctx.WorldType == EWorldType::Game)
				{
					GameWorld = Ctx.World();
					break;
				}
			}
		}

		if (!IsValid(GameWorld))
		{
			UE_LOG(LogTemp, Log, TEXT("SetCharacterClass: No active game world — class will apply on next PIE start"));
			return;
		}

		AUNSGameMode* GameMode = GameWorld->GetAuthGameMode<AUNSGameMode>();
		if (!IsValid(GameMode))
		{
			UE_LOG(LogTemp, Warning, TEXT("SetCharacterClass: Game mode is not AUNSGameMode — reparent BP_GameplayGameMode to AUNSGameMode"));
			return;
		}

		APlayerController* PC = GameWorld->GetFirstPlayerController();
		if (!IsValid(PC))
		{
			return;
		}

		AUNSPlayerCharacter* OldPawn = Cast<AUNSPlayerCharacter>(PC->GetPawn());
		if (!IsValid(OldPawn))
		{
			return;
		}

		const TSubclassOf<AUNSPlayerCharacter> TargetClass = bMage ? GameMode->MageClass : GameMode->WarriorClass;
		if (!TargetClass)
		{
			UE_LOG(LogTemp, Warning, TEXT("SetCharacterClass: %s class not set on game mode"), *ClassName);
			return;
		}

		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AUNSPlayerCharacter* NewPawn = GameWorld->SpawnActor<AUNSPlayerCharacter>(
			TargetClass, OldPawn->GetActorLocation(), OldPawn->GetActorRotation(), Params);

		if (!IsValid(NewPawn))
		{
			UE_LOG(LogTemp, Warning, TEXT("SetCharacterClass: Failed to spawn %s"), *ClassName);
			return;
		}

		PC->UnPossess();
		PC->Possess(NewPawn);
		OldPawn->Destroy();

		UE_LOG(LogTemp, Log, TEXT("SetCharacterClass: Switched to %s"), *ClassName);
	})
);

// Host-only — a remote PIE client has no authoritative AUNSGameMode, so this is a no-op
// there (same reasoning as SetCharacterClass above; unlike UFUNCTION(Exec) cheats, a global
// console command isn't gated by AGameModeBase::AllowCheats, which is what makes
// SelectCharacterClass silently fail on remote clients in listen-server PIE).
// Usage: SwapCharacterClasses
static FAutoConsoleCommand CmdSwapCharacterClasses(
	TEXT("SwapCharacterClasses"),
	TEXT("Host only. Swaps Warrior/Mage between the two connected players and respawns both pawns."),
	FConsoleCommandDelegate::CreateLambda([]()
	{
		UWorld* GameWorld = nullptr;
		if (GEngine)
		{
			for (const FWorldContext& Ctx : GEngine->GetWorldContexts())
			{
				if (Ctx.WorldType == EWorldType::PIE || Ctx.WorldType == EWorldType::Game)
				{
					GameWorld = Ctx.World();
					break;
				}
			}
		}

		if (!IsValid(GameWorld))
		{
			UE_LOG(LogTemp, Log, TEXT("SwapCharacterClasses: No active game world"));
			return;
		}

		AUNSGameMode* GameMode = GameWorld->GetAuthGameMode<AUNSGameMode>();
		if (!IsValid(GameMode))
		{
			UE_LOG(LogTemp, Warning, TEXT("SwapCharacterClasses: Must be run on the host — this instance has no authoritative game mode"));
			return;
		}

		GameMode->SwapCharacterClasses();
	})
);
