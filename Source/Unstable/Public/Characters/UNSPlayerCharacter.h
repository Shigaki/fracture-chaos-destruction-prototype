// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UNSCharacter.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "UNSPlayerCharacter.generated.h"

class UUNSInventoryComponent;
class UGameplayAbility;
class UGameplayEffect;
class UUNSInteractorComponent;
struct FOnAttributeChangeData;

UCLASS()
class UNSTABLE_API AUNSPlayerCharacter : public AUNSCharacter
{
	GENERATED_BODY()

	public:
		AUNSPlayerCharacter(const FObjectInitializer& ObjectInitializer);

		virtual void OnRep_PlayerState() override;

	protected:
		virtual void BeginPlay() override;
		virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
		virtual void Tick(float DeltaTime) override;

	public:
		virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

		virtual void PossessedBy(AController* NewController) override;
	
	protected:
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
		TObjectPtr<UUNSInteractorComponent> InteractorComponent;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
		TObjectPtr<UUNSInventoryComponent> InventoryComponent;

#pragma region Inputs
	protected:
		UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
		TObjectPtr<UInputMappingContext> PlayerDefaultMappingContext;

		UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
		TObjectPtr<UInputAction> InteractAction;

		UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
		TObjectPtr<UInputAction> LightAttackAction;

		UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
		TObjectPtr<UInputAction> HeavyAttackAction;

		UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
		TObjectPtr<UInputAction> UseHeldItemAction;

		UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
		TObjectPtr<UInputAction> DashAction;

		UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
		TObjectPtr<UInputAction> AimAction;

		UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
		TObjectPtr<UInputAction> JumpAction;

		UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
		TObjectPtr<UInputAction> CancelAction;

		UPROPERTY(EditDefaultsOnly, Category = "Enhanced Input")
		TObjectPtr<UInputAction> ToggleHotkeyListAction;

	public:
		void InputAbilityPressed(const FInputActionValue& Value, FGameplayTag InputTag);
		void InputAbilityReleased(const FInputActionValue& Value, FGameplayTag InputTag);

		void InputConfirmAbility(const FInputActionValue& Value, bool bPressed);
		void InputCancelAbility(const FInputActionValue& Value);

		// Client predicts the aim rotation locally; server must also apply it before
		// the attack ability reads GetActorForwardVector() for hit detection/projectile direction.
		// Unreliable: transient data superseded by the next click, so a dropped packet is harmless
		// and this avoids flooding the reliable RPC queue (and disconnecting) when the player spam-clicks.
		UFUNCTION(Server, Unreliable)
		void Server_SetAimRotation(FRotator NewRotation);

		// Rotates the character to face CursorWorldLocation. Called by attack abilities the moment
		// they actually commit to an attack — not on a bare Input.Attack/Input.HeavyAttack press —
		// so a blocked/on-cooldown press no longer snaps the character's facing for nothing.
		void FaceCursor();

		UFUNCTION(BlueprintImplementableEvent, Category = "UI")
		void ToggleHotkeyListUI();

	public:
		FVector CursorWorldLocation = FVector::ZeroVector;

	private:
		void InputToggleHotkeyList(const FInputActionValue& Value);

		void UpdateCursorPosition();

		UPROPERTY(EditDefaultsOnly, Category = "Cursor")
		TSubclassOf<AActor> CursorActorClass;

		UPROPERTY()
		TObjectPtr<AActor> CursorActor;

#pragma endregion Inputs

#pragma region Abilities
	public:
		// Called by GA_Dash on owning client — validated on server
		UFUNCTION(Server, Reliable)
		void Server_ExecuteDash(FVector TargetLocation, FVector DashDirection);

		// Server confirms to all clients — drives cosmetics on simulated proxies
		UFUNCTION(NetMulticast, Unreliable)
		void Multicast_DashEffect(FVector FromLocation, FVector ToLocation, FVector Direction);

	protected:
		UPROPERTY(EditDefaultsOnly, Category = "Abilities")
		TArray<TSubclassOf<UGameplayAbility>> DefaultAbilities;

		// Applied once in PossessedBy alongside DefaultAttributesEffect — regenerates Mana over time.
		// Player-only; enemies don't currently spend Mana so they don't need this.
		UPROPERTY(EditDefaultsOnly, Category = "Abilities")
		TSubclassOf<UGameplayEffect> ManaRegenEffect;

	private:
		// Tolerance for server validation — account for latency + input timing
		UPROPERTY(EditDefaultsOnly, Category = "Dash")
		float DashValidationTolerance = 1.2f;
#pragma endregion Abilities

#pragma region Death
	public:
		void Die();

		UFUNCTION(BlueprintPure, Category="Character")
		bool IsDead() const { return bIsDead; }

		// Implement in Blueprint to play death animation, show respawn screen, etc.
		UFUNCTION(BlueprintImplementableEvent, Category="Character")
		void OnDeath();

	private:
		void OnHealthChanged(const FOnAttributeChangeData& Data);

		bool bIsDead = false;
#pragma endregion Death
};
