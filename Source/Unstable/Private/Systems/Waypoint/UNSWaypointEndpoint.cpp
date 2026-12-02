// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/Waypoint/UNSWaypointEndpoint.h"

#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"


AUNSWaypointEndpoint::AUNSWaypointEndpoint()
{
	PrimaryActorTick.bCanEverTick = false;
	bIsEditorOnlyActor = false;

	DebugCapsule = CreateDefaultSubobject<UCapsuleComponent>("DebugCapsule");
	DebugCapsule->SetCapsuleSize(34.f, 88.f);
	DebugCapsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	DebugCapsule->SetHiddenInGame(true);
	RootComponent = DebugCapsule;

	FacingArrow = CreateDefaultSubobject<UArrowComponent>("FacingArrow");
	FacingArrow->SetupAttachment(RootComponent);
	FacingArrow->SetHiddenInGame(true);
}
