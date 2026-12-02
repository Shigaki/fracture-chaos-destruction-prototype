// Fill out your copyright notice in the Description page of Project Settings.

#include "Core/UNSGameState.h"

#include "Net/UnrealNetwork.h"

void AUNSGameState::SetMatchState(EUNSMatchState NewState)
{
	if (!HasAuthority() || MatchState == NewState)
	{
		return;
	}

	MatchState = NewState;

	// The server doesn't get its own RepNotify — broadcast locally too.
	OnRep_MatchState();
}

void AUNSGameState::OnRep_MatchState()
{
	OnMatchStateChanged.Broadcast(MatchState);
}

void AUNSGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AUNSGameState, MatchState);
}
