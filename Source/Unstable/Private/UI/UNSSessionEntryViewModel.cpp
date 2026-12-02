// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/UNSSessionEntryViewModel.h"

void UUNSSessionEntryViewModel::SetFromSessionResult(const FUNSSessionResult& Result, int32 InSessionIndex)
{
	SetHostName(FText::FromString(Result.HostName));
	SetCurrentPlayers(Result.CurrentPlayers);
	SetMaxPlayers(Result.MaxPlayers);
	SetPingInMs(Result.PingInMs);
	SessionIndex = InSessionIndex;
}
