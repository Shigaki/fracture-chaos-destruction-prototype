// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnableSkills/UNSChargeBolt.h"


// Sets default values
AUNSChargeBolt::AUNSChargeBolt()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AUNSChargeBolt::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AUNSChargeBolt::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

