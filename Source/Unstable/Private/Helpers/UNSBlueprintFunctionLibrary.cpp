// Fill out your copyright notice in the Description page of Project Settings.

#include "Helpers/UNSBlueprintFunctionLibrary.h"

#include "Systems/InventorySystem/UNSInventorySettings.h"
#include "Systems/InteractionSystem/UNSInteractionSettings.h"

const UUNSInventorySettings* UUNSBlueprintFunctionLibrary::GetInventorySettings()
{
	return GetDefault<UUNSInventorySettings>();
}

const UUNSInteractionSettings* UUNSBlueprintFunctionLibrary::GetInteractionSettings()
{
	return GetDefault<UUNSInteractionSettings>();
}
