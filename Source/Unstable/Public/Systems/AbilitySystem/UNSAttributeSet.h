// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "UNSAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * 
 */
UCLASS()
class UNSTABLE_API UUNSAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

	public:
		UUNSAttributeSet();

		virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
		virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
		virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
		virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
		virtual void PostAttributeBaseChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) const override;

		virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

		UPROPERTY(BlueprintReadOnly, Category="Attributes", ReplicatedUsing=OnRep_Health)
		FGameplayAttributeData Health;
		ATTRIBUTE_ACCESSORS(UUNSAttributeSet, Health)

		UPROPERTY(BlueprintReadOnly, Category="Attributes", ReplicatedUsing=OnRep_MaxHealth)
		FGameplayAttributeData MaxHealth;
		ATTRIBUTE_ACCESSORS(UUNSAttributeSet, MaxHealth)

		UPROPERTY(BlueprintReadOnly, Category="Attributes", ReplicatedUsing=OnRep_MoveSpeed)
		FGameplayAttributeData MoveSpeed;
		ATTRIBUTE_ACCESSORS(UUNSAttributeSet, MoveSpeed)

		UPROPERTY(BlueprintReadOnly, Category="Attributes", ReplicatedUsing=OnRep_MoveSpeedMultiplier)
		FGameplayAttributeData MoveSpeedMultiplier;
		ATTRIBUTE_ACCESSORS(UUNSAttributeSet, MoveSpeedMultiplier)

		UPROPERTY(BlueprintReadOnly, Category="Attributes", ReplicatedUsing=OnRep_Mana)
		FGameplayAttributeData Mana;
		ATTRIBUTE_ACCESSORS(UUNSAttributeSet, Mana)

		UPROPERTY(BlueprintReadOnly, Category="Attributes", ReplicatedUsing=OnRep_MaxMana)
		FGameplayAttributeData MaxMana;
		ATTRIBUTE_ACCESSORS(UUNSAttributeSet, MaxMana)

		// Meta attribute — not replicated, consumed in PostGameplayEffectExecute each hit
		UPROPERTY(BlueprintReadOnly, Category="Attributes")
		FGameplayAttributeData Damage;
		ATTRIBUTE_ACCESSORS(UUNSAttributeSet, Damage)

		UPROPERTY(BlueprintReadOnly, Category="Attributes", ReplicatedUsing=OnRep_CritChance)
		FGameplayAttributeData CritChance;
		ATTRIBUTE_ACCESSORS(UUNSAttributeSet, CritChance)

		UPROPERTY(BlueprintReadOnly, Category="Attributes", ReplicatedUsing=OnRep_CritMultiplier)
		FGameplayAttributeData CritMultiplier;
		ATTRIBUTE_ACCESSORS(UUNSAttributeSet, CritMultiplier)

		UPROPERTY(EditDefaultsOnly, Category="Combat")
		float DefaultKnockbackSpeed = 600.f;

		UFUNCTION()
		void OnRep_Health(const FGameplayAttributeData& OldValue);

		UFUNCTION()
		void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

		UFUNCTION()
		void OnRep_MoveSpeed(const FGameplayAttributeData& OldValue);

		UFUNCTION()
		void OnRep_MoveSpeedMultiplier(const FGameplayAttributeData& OldValue);

		UFUNCTION()
		void OnRep_Mana(const FGameplayAttributeData& OldValue);

		UFUNCTION()
		void OnRep_MaxMana(const FGameplayAttributeData& OldValue);

		UFUNCTION()
		void OnRep_CritChance(const FGameplayAttributeData& OldValue);

		UFUNCTION()
		void OnRep_CritMultiplier(const FGameplayAttributeData& OldValue);

};
