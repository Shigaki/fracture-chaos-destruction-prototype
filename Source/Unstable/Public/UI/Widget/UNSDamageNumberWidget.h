// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/UNSDamageNumberActor.h"
#include "UNSDamageNumberWidget.generated.h"

class UTextBlock;

UCLASS()
class UNSTABLE_API UUNSDamageNumberWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void SetDamageInfo(const float Amount, const EUNSDamageType DamageType);

protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> DamageText;

	UFUNCTION(BlueprintImplementableEvent)
	void PlayDamageAnimation();
};
