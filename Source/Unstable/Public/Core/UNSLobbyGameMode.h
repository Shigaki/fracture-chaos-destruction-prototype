// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "UNSLobbyGameMode.generated.h"

// GameMode for the pre-match lobby level. Deliberately separate from AUNSGameMode so none of
// the 2-player/character-select logic (RedPlayerIndex/BluePlayerIndex, PostLogin auto-assign)
// runs on the lobby map -- players just wait here until the host calls
// UUNSSessionSubsystem::StartMatch, which ServerTravels everyone into the real match level.
UCLASS()
class UNSTABLE_API AUNSLobbyGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AUNSLobbyGameMode();
};
