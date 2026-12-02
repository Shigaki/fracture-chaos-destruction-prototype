// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "UNSInteractionSettings.generated.h"

/**
 * 
 */
UCLASS(Config=Game, DefaultConfig, meta = (DisplayName="UNS Interaction System"))
class UNSTABLE_API UUNSInteractionSettings : public UDeveloperSettings
{
	GENERATED_BODY()

	public:
		UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="Interaction")
		float InteractionRange = 300.f;
};
