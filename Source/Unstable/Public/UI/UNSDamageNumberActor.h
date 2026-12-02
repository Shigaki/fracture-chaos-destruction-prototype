// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UNSDamageNumberActor.generated.h"

class UWidgetComponent;
class UUNSDamageNumberWidget;

UENUM(BlueprintType)
enum class EUNSDamageType : uint8
{
	Normal,
	Critical,
	Burning,
	Bleeding,
	Poisoned,
	Chilled,
	Frozen
};

UCLASS()
class UNSTABLE_API AUNSDamageNumberActor : public AActor
{
	GENERATED_BODY()

public:
	AUNSDamageNumberActor();

	void Init(const float Amount, const EUNSDamageType DamageType);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> WidgetComponent;
};
