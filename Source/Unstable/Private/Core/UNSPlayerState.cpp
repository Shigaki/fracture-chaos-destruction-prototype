// Fill out your copyright notice in the Description page of Project Settings.

#include "Core/UNSPlayerState.h"

#include "Net/UnrealNetwork.h"

void AUNSPlayerState::SetSelectedClass(EUNSCharacterClass NewClass)
{
	if (!HasAuthority() || SelectedClass == NewClass)
	{
		return;
	}

	SelectedClass = NewClass;

	// The server doesn't get its own RepNotify — broadcast locally too.
	OnRep_SelectedClass();
}

void AUNSPlayerState::OnRep_SelectedClass()
{
	OnSelectedClassChanged.Broadcast(SelectedClass);
}

void AUNSPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AUNSPlayerState, SelectedClass);
}
