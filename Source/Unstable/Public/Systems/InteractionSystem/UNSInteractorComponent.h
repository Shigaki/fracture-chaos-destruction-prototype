// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UNSInteractorComponent.generated.h"


/*
 * Add this component to a Character to make it able to interact with Interactable Items.
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UNSTABLE_API UUNSInteractorComponent : public UActorComponent
{
	GENERATED_BODY()

	public:	
		// Sets default values for this component's properties
		UUNSInteractorComponent();
		
		/**
		 * The currently focused interactable item.
		 * If an item is focused, it means that the player can interact with it.
		 *
		 * This is a read-only property because it is auto-managed by the UUNSInteractorComponent.
		 * You should not set this property manually.
		 *
		 * @see UInteractableInterface::OnFocusBegin
		 * @see UInteractableInterface::OnFocusEnd
		 */
		UPROPERTY(BlueprintReadOnly)
		TObjectPtr<AActor> CurrentInteractableItem = nullptr;

	protected:
		// Called when the game starts
		virtual void BeginPlay() override;
			
		/**
		 * The owning character of this component.
		 * This component is meant to be added to a Character.
		 */
		UPROPERTY()
		TObjectPtr<AActor> OwningCharacter = nullptr;

	public:	
		// Called every frame
		virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		void TryInteract();

		void Server_RequestInteraction(AActor* Target);

	private:

		bool IsTargetInRange(const AActor* Target) const;
		
};
