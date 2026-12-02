// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UNSEnemySpawner.generated.h"

class AUNSEnemyCharacter;

// Placed in a level to spawn a single enemy at BeginPlay (authority-only).
// Deliberately dumb — no waves/economy. See Docs/HowTo/AddNewEnemy.md.
UCLASS()
class UNSTABLE_API AUNSEnemySpawner : public AActor
{
	GENERATED_BODY()

public:
	AUNSEnemySpawner();

	UPROPERTY(EditAnywhere, Category = "Spawner")
	TSubclassOf<AUNSEnemyCharacter> EnemyClass;

protected:
	virtual void BeginPlay() override;
};
