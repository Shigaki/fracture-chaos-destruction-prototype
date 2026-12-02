// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "UI/UNSDamageNumberActor.h"
#include "UNSCharacter.generated.h"

class UGameplayEffect;
class UUNSAttributeSet;
class UUNSAbilitySystemComponent;
class UUNSHitstopComponent;

UCLASS()
class UNSTABLE_API AUNSCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

	public:
		AUNSCharacter(const FObjectInitializer& ObjectInitializer);

		virtual void PossessedBy(AController* NewController) override;

		UFUNCTION(NetMulticast, Unreliable)
		void Multicast_ShowDamageNumber(const float Amount, const FVector WorldLocation, const EUNSDamageType DamageType);

		UFUNCTION(NetMulticast, Unreliable)
		void Multicast_TriggerHitstop(float Duration);

	protected:
		virtual void BeginPlay() override;

		UPROPERTY(EditDefaultsOnly, Category="UI")
		TSubclassOf<AUNSDamageNumberActor> DamageNumberActorClass;

#pragma region Ability System

	public:
		virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
		
	protected:
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ability System")
		TObjectPtr<UUNSAbilitySystemComponent> AbilitySystemComponent;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ability System")
		TObjectPtr<UUNSAttributeSet> AttributeSet;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
		TObjectPtr<UUNSHitstopComponent> HitstopComponent;

		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ability System")
		TSubclassOf<UGameplayEffect> DefaultAttributesEffect;

#pragma endregion Ability System

};
