// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/Waypoint/UNSWaypointSubsystem.h"
#include "Systems/Waypoint/UNSWaypointBase.h"

TArray<APlayerController*> UUNSWaypointSubsystem::GetCurrentParty() const
{
	TArray<APlayerController*> Result;
	if (const UWorld* World = GetGameInstance()->GetWorld())
	{
		for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		{
			if (APlayerController* PC = It->Get(); IsValid(PC) && IsValid(PC->GetPawn()))
				Result.Add(PC);
		}
	}
	
	return Result;
}

int UUNSWaypointSubsystem::GetCurrentPartySize() const
{
	return GetCurrentParty().Num();
}

void UUNSWaypointSubsystem::RegisterWaypoint(AUNSWaypointBase* Waypoint)
{
	if (Waypoint && !ActiveWaypoints.Contains(Waypoint))
		ActiveWaypoints.Add(Waypoint);
}

void UUNSWaypointSubsystem::UnregisterWaypoint(AUNSWaypointBase* Waypoint)
{
	ActiveWaypoints.Remove(Waypoint);
}