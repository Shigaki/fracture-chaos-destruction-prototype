// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnableSkills/UNSHomingBolt.h"


// Sets default values
AUNSHomingBolt::AUNSHomingBolt()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AUNSHomingBolt::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AUNSHomingBolt::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

