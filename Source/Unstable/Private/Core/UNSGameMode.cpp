// Fill out your copyright notice in the Description page of Project Settings.

#include "Core/UNSGameMode.h"

#include "EngineUtils.h"
#include "UNSConsoleVariableManager.h"
#include "Characters/UNSPlayerCharacter.h"
#include "Characters/UNSEnemyCharacter.h"
#include "Controllers/UNSPlayerController.h"
#include "Core/UNSGameState.h"
#include "Core/UNSPlayerState.h"

namespace
{
	bool IsDevCheatClassActive()
	{
		const FString ClassName = CVarCharacterClass.GetValueOnGameThread();
		return ClassName.Equals(TEXT("Mage"), ESearchCase::IgnoreCase)
			|| ClassName.Equals(TEXT("Warrior"), ESearchCase::IgnoreCase);
	}

	// This is a fixed 2-player co-op game — Red is always GameState::PlayerArray[0]
	// (first to join), Blue is always PlayerArray[1]. Named instead of raw 0/1 indices
	// so call sites read as "which player" rather than "which slot".
	constexpr int32 RedPlayerIndex = 0;
	constexpr int32 BluePlayerIndex = 1;
}

AUNSGameMode::AUNSGameMode()
{
	GameStateClass = AUNSGameState::StaticClass();
	PlayerStateClass = AUNSPlayerState::StaticClass();

	// A non-seamless ServerTravel (the default) destroys the listen server's NetDriver and
	// immediately recreates one for the new world. With SteamSockets, the old listen socket's
	// Steamworks-side teardown (CloseListenSocket on the P2P virtual port) is asynchronous and
	// doesn't always finish before the new NetDriver tries to open a fresh listen socket on
	// that same fixed vport in the same tick, so InitListen fails with "Already have a listen
	// socket on P2P vport 7777" and the whole session dies back to the default map. Seamless
	// travel keeps the existing NetDriver and connections alive across the map switch instead
	// of tearing down and recreating the listen socket at all, avoiding the race entirely --
	// this is exactly the Lobby -> gameplay-map transition UUNSSessionSubsystem::StartMatch does.
	bUseSeamlessTravel = true;
}

UClass* AUNSGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	if (const AUNSPlayerState* PS = InController ? InController->GetPlayerState<AUNSPlayerState>() : nullptr)
	{
		if (PS->GetSelectedClass() == EUNSCharacterClass::Mage && MageClass)
		{
			return MageClass;
		}

		if (PS->GetSelectedClass() == EUNSCharacterClass::Warrior && WarriorClass)
		{
			return WarriorClass;
		}
	}

	// Fallback for solo/dev testing via the SetCharacterClass cheat CVar
	const FString ClassName = CVarCharacterClass.GetValueOnGameThread();

	if (ClassName.Equals(TEXT("Mage"), ESearchCase::IgnoreCase) && MageClass)
	{
		return MageClass;
	}

	if (ClassName.Equals(TEXT("Warrior"), ESearchCase::IgnoreCase) && WarriorClass)
	{
		return WarriorClass;
	}

	return Super::GetDefaultPawnClassForController_Implementation(InController);
}

bool AUNSGameMode::PlayerCanRestart_Implementation(APlayerController* Player)
{
	// Dev/solo cheat bypasses character-select entirely, preserving the existing solo workflow
	if (IsDevCheatClassActive())
	{
		return Super::PlayerCanRestart_Implementation(Player);
	}

	if (const AUNSPlayerState* PS = Player ? Player->GetPlayerState<AUNSPlayerState>() : nullptr)
	{
		if (PS->GetSelectedClass() == EUNSCharacterClass::None)
		{
			return false;
		}
	}

	return Super::PlayerCanRestart_Implementation(Player);
}

void AUNSGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority() && IsDevCheatClassActive())
	{
		GetWorldTimerManager().SetTimerForNextTick(this, &AUNSGameMode::StartMatchImmediately);
	}
}

void AUNSGameMode::StartMatchImmediately()
{
	AUNSGameState* GS = GetGameState<AUNSGameState>();
	if (!IsValid(GS))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] GameState is not valid"), *FString(__FUNCTION__));
		return;
	}

	GS->SetMatchState(EUNSMatchState::InProgress);
}

bool AUNSGameMode::TryAssignCharacterClass(AUNSPlayerController* Requester, EUNSCharacterClass RequestedClass)
{
	if (!IsValid(Requester))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Requester is not valid"), *FString(__FUNCTION__));
		return false;
	}

	if (RequestedClass == EUNSCharacterClass::None)
	{
		return false;
	}

	AUNSPlayerState* PS = Requester->GetPlayerState<AUNSPlayerState>();
	if (!IsValid(PS))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] PlayerState is not valid"), *FString(__FUNCTION__));
		return false;
	}

	AUNSGameState* GS = GetGameState<AUNSGameState>();
	if (!IsValid(GS) || GS->GetMatchState() != EUNSMatchState::WaitingToStart)
	{
		return false;
	}

	// Already locked in — no take-backs once a class has been picked
	if (PS->GetSelectedClass() != EUNSCharacterClass::None)
	{
		return false;
	}

	// No dupped hero — reject if another connected player already holds this class
	for (const APlayerState* OtherPS : GS->PlayerArray)
	{
		const AUNSPlayerState* OtherUNSPS = Cast<AUNSPlayerState>(OtherPS);
		if (IsValid(OtherUNSPS) && OtherUNSPS != PS && OtherUNSPS->GetSelectedClass() == RequestedClass)
		{
			return false;
		}
	}

	PS->SetSelectedClass(RequestedClass);
	RespawnPlayerWithCurrentClass(Requester);

	CheckMatchReady();

	return true;
}

void AUNSGameMode::PostLogin(APlayerController* NewPlayer)
{
	// Temporary stand-in for character-select UI: preset by join order so 2-player
	// PIE/listen-server co-op is testable without a working select screen yet.
	// Skipped entirely when the SetCharacterClass dev cheat is active.
	if (!IsDevCheatClassActive())
	{
		if (AUNSPlayerState* PS = NewPlayer ? NewPlayer->GetPlayerState<AUNSPlayerState>() : nullptr)
		{
			if (AUNSGameState* GS = GetGameState<AUNSGameState>())
			{
				const int32 PlayerIndex = GS->PlayerArray.IndexOfByKey(PS);
				const EUNSCharacterClass PresetClass =
					(PlayerIndex == RedPlayerIndex) ? EUNSCharacterClass::Warrior : EUNSCharacterClass::Mage;

				PS->SetSelectedClass(PresetClass);
				CheckMatchReady();
			}
		}
	}

	// Runs after the preset above so the engine's default login-time spawn
	// (via PlayerCanRestart/GetDefaultPawnClassForController) picks up the right class.
	Super::PostLogin(NewPlayer);
}

void AUNSGameMode::RespawnPlayerWithCurrentClass(APlayerController* PC)
{
	if (!IsValid(PC))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] PlayerController is not valid"), *FString(__FUNCTION__));
		return;
	}

	const AUNSPlayerState* PS = PC->GetPlayerState<AUNSPlayerState>();
	if (!IsValid(PS))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] PlayerState is not valid"), *FString(__FUNCTION__));
		return;
	}

	const TSubclassOf<AUNSPlayerCharacter> TargetClass =
		(PS->GetSelectedClass() == EUNSCharacterClass::Mage) ? MageClass : WarriorClass;

	if (!TargetClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Target class not assigned on game mode"), *FString(__FUNCTION__));
		return;
	}

	APawn* OldPawn = PC->GetPawn();

	FTransform SpawnTransform = FTransform::Identity;
	if (IsValid(OldPawn))
	{
		SpawnTransform = OldPawn->GetActorTransform();
	}
	else if (AActor* StartSpot = FindPlayerStart(PC))
	{
		SpawnTransform = StartSpot->GetActorTransform();
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AUNSPlayerCharacter* NewPawn = GetWorld()->SpawnActor<AUNSPlayerCharacter>(
		TargetClass, SpawnTransform.GetLocation(), SpawnTransform.Rotator(), Params);

	if (!IsValid(NewPawn))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to spawn %s"), *FString(__FUNCTION__), *TargetClass->GetName());
		return;
	}

	PC->UnPossess();
	PC->Possess(NewPawn);

	if (IsValid(OldPawn))
	{
		OldPawn->Destroy();
	}
}

void AUNSGameMode::SwapCharacterClasses()
{
	AUNSGameState* GS = GetGameState<AUNSGameState>();
	if (!IsValid(GS) || GS->PlayerArray.Num() != 2)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Need exactly 2 connected players to swap"), *FString(__FUNCTION__));
		return;
	}

	AUNSPlayerState* RedPS = Cast<AUNSPlayerState>(GS->PlayerArray[RedPlayerIndex]);
	AUNSPlayerState* BluePS = Cast<AUNSPlayerState>(GS->PlayerArray[BluePlayerIndex]);
	if (!IsValid(RedPS) || !IsValid(BluePS))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] PlayerState is not valid"), *FString(__FUNCTION__));
		return;
	}

	const EUNSCharacterClass RedClass = RedPS->GetSelectedClass();
	const EUNSCharacterClass BlueClass = BluePS->GetSelectedClass();

	APlayerController* RedPC = Cast<APlayerController>(RedPS->GetOwner());
	APlayerController* BluePC = Cast<APlayerController>(BluePS->GetOwner());

	RedPS->SetSelectedClass(BlueClass);
	BluePS->SetSelectedClass(RedClass);

	RespawnPlayerWithCurrentClass(RedPC);
	RespawnPlayerWithCurrentClass(BluePC);

	UE_LOG(LogTemp, Log, TEXT("SwapCharacterClasses: Swapped player classes"));
}

void AUNSGameMode::CheckMatchReady()
{
	AUNSGameState* GS = GetGameState<AUNSGameState>();
	if (!IsValid(GS) || GS->GetMatchState() != EUNSMatchState::WaitingToStart)
	{
		return;
	}

	if (GS->PlayerArray.Num() == 0)
	{
		return;
	}

	for (const APlayerState* PlayerStateEntry : GS->PlayerArray)
	{
		const AUNSPlayerState* PS = Cast<AUNSPlayerState>(PlayerStateEntry);
		if (!IsValid(PS) || PS->GetSelectedClass() == EUNSCharacterClass::None)
		{
			return;
		}
	}

	GS->SetMatchState(EUNSMatchState::InProgress);
}

void AUNSGameMode::NotifyEnemyDied()
{
	CheckWinCondition();
}

void AUNSGameMode::NotifyPlayerDied()
{
	CheckLoseCondition();
}

void AUNSGameMode::CheckWinCondition()
{
	AUNSGameState* GS = GetGameState<AUNSGameState>();
	if (!IsValid(GS) || GS->GetMatchState() != EUNSMatchState::InProgress)
	{
		return;
	}

	for (TActorIterator<AUNSEnemyCharacter> It(GetWorld()); It; ++It)
	{
		if (!It->IsDead())
		{
			return;
		}
	}

	GS->SetMatchState(EUNSMatchState::Won);
}

void AUNSGameMode::CheckLoseCondition()
{
	AUNSGameState* GS = GetGameState<AUNSGameState>();
	if (!IsValid(GS) || GS->GetMatchState() != EUNSMatchState::InProgress)
	{
		return;
	}

	for (TActorIterator<AUNSPlayerCharacter> It(GetWorld()); It; ++It)
	{
		if (!It->IsDead())
		{
			return;
		}
	}

	GS->SetMatchState(EUNSMatchState::Lost);
}
