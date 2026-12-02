// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnableSkills/UNSArcaneProjectile.h"


// Sets default values
AUNSArcaneProjectile::AUNSArcaneProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AUNSArcaneProjectile::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AUNSArcaneProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

