// Fill out your copyright notice in the Description page of Project Settings.

#include "Core/UNSMenuGameMode.h"
#include "Controllers/UNSMenuPlayerController.h"

AUNSMenuGameMode::AUNSMenuGameMode()
{
	PlayerControllerClass = AUNSMenuPlayerController::StaticClass();
}
