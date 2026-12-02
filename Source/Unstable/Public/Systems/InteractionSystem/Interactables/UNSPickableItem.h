// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UNSBaseInteractable.h"
#include "UNSPickableItem.generated.h"

class AUNSCharacter;
class UGameplayEffect;

/**
 * Base class for pickable items.
 * Functions must be called by the InventoryComponent.
 */
UCLASS()
class UNSTABLE_API AUNSPickableItem : public AUNSBaseInteractable
{
	GENERATED_BODY()

	public:
		AUNSPickableItem();

	protected:
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
		TObjectPtr<UStaticMeshComponent> Mesh;

		UPROPERTY(EditAnywhere, BlueprintReadWrite)
		float ThrowStrength = 1000.f;

	public:
		virtual void Interact_Implementation(AActor* Interactor) override;
		
		/**
		 * Pickup the item and attach it to the character.
		 *
		 * @param Character The character to pick up the item.
		 * @return True if the item was successfully picked up, false otherwise.
		 */
		bool Pickup(ACharacter* Character);
		
		/**
		 * Drop the item and detach it from the character.
		 *
		 * If the item is attached to the character, it will be dropped
		 * and detached from the character. If the item is not attached
		 * to the character, this function does nothing.
		 */
		void Drop();

		/**
		 * Throw the item in the specified direction.
		 *
		 * This function will throw the item in the specified direction.
		 * The item will be detached from the character and thrown in the
		 * direction specified by the Direction parameter. The item will
		 * behave as if it were thrown and will use the ThrowStrength
		 * property to determine the strength of the throw.
		 *
		 * @param Direction The direction to throw the item.
		 * @param ChargeTime The duration that the input key was held in seconds.
		 */
		void Throw(const FVector& Direction, const float ChargeTime);
};
