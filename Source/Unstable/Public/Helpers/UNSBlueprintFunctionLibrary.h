// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "UNSBlueprintFunctionLibrary.generated.h"

class UUNSInteractionSettings;
class UUNSInventorySettings;
/**
 * 
 */
UCLASS()
class UNSTABLE_API UUNSBlueprintFunctionLibrary : public UObject
{
	GENERATED_BODY()

	public:
		UFUNCTION(BlueprintPure, Category="Developer Settings")
		static const UUNSInventorySettings* GetInventorySettings();

		UFUNCTION(BlueprintPure, Category="Developer Settings")
		static const UUNSInteractionSettings* GetInteractionSettings();
};
