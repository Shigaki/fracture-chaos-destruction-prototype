// Fill out your copyright notice in the Description page of Project Settings.

#include "Core/UNSEnemySpawner.h"

#include "Characters/UNSEnemyCharacter.h"

AUNSEnemySpawner::AUNSEnemySpawner()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>("Root");
	SetRootComponent(Root);
}

void AUNSEnemySpawner::BeginPlay()
{
	Super::BeginPlay();

	if (!HasAuthority())
	{
		return;
	}

	if (!EnemyClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] EnemyClass is not valid"), *FString(__FUNCTION__));
		return;
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	GetWorld()->SpawnActor<AUNSEnemyCharacter>(EnemyClass, GetActorLocation(), GetActorRotation(), Params);
}
