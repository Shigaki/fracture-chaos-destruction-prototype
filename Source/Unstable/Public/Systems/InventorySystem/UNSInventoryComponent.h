// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UNSInventoryComponent.generated.h"


class UUNSHoldingItemEffect;
class UGameplayEffect;
class AUNSPickableItem;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UNSTABLE_API UUNSInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

	public:
		UUNSInventoryComponent();

		UFUNCTION(Server, Reliable)
		void Server_PickupItem(AUNSPickableItem* Item);
		
		UFUNCTION(Server, Reliable)
		void Server_DropItem();

		UFUNCTION(Server, Reliable)
		void Server_ThrowItem(const FVector& Direction, const float ChargeTime);

		UFUNCTION()
		void Predict_PickupItem(AUNSPickableItem* Item);
		
		UFUNCTION()
		void Predict_DropItem();

		UFUNCTION()
		void Predict_ThrowItem(const FVector& Direction, const float ChargeTime);

		AUNSPickableItem* GetHeldItem() const { return HeldItem; }

		virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	protected:

		UPROPERTY(Replicated)
		TObjectPtr<AUNSPickableItem> HeldItem;

		TSubclassOf<UUNSHoldingItemEffect> HoldingItemEffect;

		
};
