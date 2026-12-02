// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UNSBaseProjectile.h"
#include "UNSChargeBolt.generated.h"

UCLASS()
class UNSTABLE_API AUNSChargeBolt : public AUNSBaseProjectile
{
	GENERATED_BODY()

	public:
		// Sets default values for this actor's properties
		AUNSChargeBolt();

	protected:
		// Called when the game starts or when spawned
		virtual void BeginPlay() override;

	public:
		// Called every frame
		virtual void Tick(float DeltaTime) override;
};
