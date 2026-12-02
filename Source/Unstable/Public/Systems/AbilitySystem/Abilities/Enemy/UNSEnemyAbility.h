// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Systems/AbilitySystem/Abilities/Commons/UNSBaseAbility.h"
#include "UNSEnemyAbility.generated.h"

// Marker base class for all AI-driven enemy abilities.
// Subclass this (not UUNSBaseAbility directly) for any ability used exclusively by enemies.
UCLASS(Abstract)
class UNSTABLE_API UUNSEnemyAbility : public UUNSBaseAbility
{
	GENERATED_BODY()
};
