// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "UNSMenuGameMode.generated.h"

// GameMode for the main menu level. Deliberately separate from AUNSGameMode so none of the
// 2-player/character-select logic (RedPlayerIndex/BluePlayerIndex, PostLogin auto-assign)
// runs on the menu map.
UCLASS()
class UNSTABLE_API AUNSMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AUNSMenuGameMode();
};
