#pragma once

#include "CoreMinimal.h"
#include "UNSWaypointEnums.generated.h"


UENUM(BlueprintType)
enum class EWaypointMode : uint8
{
	SelfOnly        UMETA(DisplayName = "Teleport Self Only"),
	AllPlayers      UMETA(DisplayName = "Teleport All Players")
};

UENUM(BlueprintType)
enum class EWaypointState : uint8
{
	Locked,
	Available,
	Activating,
	Used
};