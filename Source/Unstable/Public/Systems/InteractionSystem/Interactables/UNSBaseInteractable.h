// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Systems/InteractionSystem/UNSInteractableInterface.h"
#include "UNSBaseInteractable.generated.h"

class UWidgetComponent;

UCLASS()
class UNSTABLE_API AUNSBaseInteractable : public AActor, public IUNSInteractableInterface
{
	GENERATED_BODY()

	public:
		AUNSBaseInteractable();

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
		TObjectPtr<UWidgetComponent> InteractionWidget;

		virtual void OnFocusBegin_Implementation(AActor* Interactor) override;
		virtual void OnFocusEnd_Implementation(AActor* Interactor) override;
		
		virtual void Interact_Implementation(AActor* Interactor) override;
};
