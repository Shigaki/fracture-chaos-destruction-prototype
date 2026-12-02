// Fill out your copyright notice in the Description page of Project Settings.

#include "Core/UNSLobbyGameMode.h"
#include "Controllers/UNSLobbyPlayerController.h"

AUNSLobbyGameMode::AUNSLobbyGameMode()
{
	PlayerControllerClass = AUNSLobbyPlayerController::StaticClass();
}
