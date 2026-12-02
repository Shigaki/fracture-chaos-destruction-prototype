// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "UNSInventorySettings.generated.h"

/**
 * 
 */
UCLASS(Config=Game, DefaultConfig, meta = (DisplayName="UNS Inventory System"))
class UNSTABLE_API UUNSInventorySettings : public UDeveloperSettings
{
	GENERATED_BODY()

	public:
		UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="Held Item")
		float MinThrowStrength = 600.f;
		
		UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="Held Item")
		float MaxThrowStrength = 1800.f;

		UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="Held Item")
		float MaxChargeTime = 2.5f;		
};
