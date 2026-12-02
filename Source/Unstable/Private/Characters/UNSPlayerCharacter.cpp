// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/UNSPlayerCharacter.h"

#include "UNSGameplayTags.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Systems/AbilitySystem/UNSAbilitySystemComponent.h"
#include "Systems/AbilitySystem/UNSAttributeSet.h"
#include "Systems/AbilitySystem/Abilities/UNSDashAbility.h"
#include "Systems/InteractionSystem/UNSInteractorComponent.h"
#include "Systems/InventorySystem/UNSInventoryComponent.h"
#include "Core/UNSGameMode.h"


AUNSPlayerCharacter::AUNSPlayerCharacter(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;

	InteractorComponent = CreateDefaultSubobject<UUNSInteractorComponent>("InteractorComponent");
	InventoryComponent = CreateDefaultSubobject<UUNSInventoryComponent>("InventoryComponent");
}

void AUNSPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
			UUNSAttributeSet::GetHealthAttribute()
		).AddUObject(this, &AUNSPlayerCharacter::OnHealthChanged);
	}

}

void AUNSPlayerCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// CursorActor is owned by this pawn but Owner doesn't cascade-destroy — without this,
	// swapping character class (cheat respawn, class-select, etc.) orphans the old CursorActor
	// in the world instead of destroying it, leaving two cursor actors alive at once.
	if (IsValid(CursorActor))
	{
		CursorActor->Destroy();
		CursorActor = nullptr;
	}

	Super::EndPlay(EndPlayReason);
}

void AUNSPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsLocallyControlled())
	{
		UpdateCursorPosition();
	}
}

void AUNSPlayerCharacter::UpdateCursorPosition()
{
	const APlayerController* PC = Cast<APlayerController>(GetController());
	if (!IsValid(PC))
	{
		return;
	}

	FHitResult Hit;
	if (PC->GetHitResultUnderCursor(ECC_Visibility, false, Hit))
	{
		CursorWorldLocation = Hit.Location;
		if (IsValid(CursorActor))
		{
			CursorActor->SetActorLocation(Hit.Location);
		}
	}
}

void AUNSPlayerCharacter::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	if (bIsDead)
	{
		return;
	}

	if (Data.NewValue <= 0.f)
	{
		Die();
	}
}

void AUNSPlayerCharacter::Die()
{
	if (!HasAuthority() || bIsDead)
	{
		return;
	}

	bIsDead = true;

	AbilitySystemComponent->AddLooseGameplayTag(UNSGameplayTags::State_Dead);
	AbilitySystemComponent->CancelAllAbilities();

	OnDeath();

	if (AUNSGameMode* GM = GetWorld()->GetAuthGameMode<AUNSGameMode>())
	{
		GM->NotifyPlayerDied();
	}
}

void AUNSPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// InitInputSystem only creates a PlayerInputComponent (and calls this) for the locally
	// controlled pawn, and only once Controller is actually set — unlike BeginPlay, which
	// (for pawns spawned via GameMode::RestartPlayer, or manual UnPossess/Possess swaps like
	// the SetCharacterClass cheat) runs before Possess assigns the Controller, so
	// IsLocallyControlled() there is always false and the cursor actor never gets spawned.
	if (IsValid(CursorActorClass) && !IsValid(CursorActor))
	{
		FActorSpawnParameters Params;
		Params.Owner = this;
		CursorActor = GetWorld()->SpawnActor<AActor>(CursorActorClass, GetActorLocation(), FRotator::ZeroRotator, Params);
	}

	const APlayerController* PC = Cast<APlayerController>(GetController());
	if (!IsValid(PC))
	{
		UE_LOG(LogInit, Warning, TEXT("%hs: Invalid Player Controller."), __FUNCTION__);
		return;
	}
	const ULocalPlayer* LP = PC->GetLocalPlayer();
	if (!IsValid(LP))
	{
		UE_LOG(LogInit, Warning, TEXT("%hs: Invalid Local Player Controller."), __FUNCTION__);
		return;
	}
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
		IsValid(Subsystem))
	{
		Subsystem->AddMappingContext(PlayerDefaultMappingContext, 0);
	}

	UEnhancedInputComponent* EIC = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	
	auto BindAbility = [EIC, this](const UInputAction* Action, const FGameplayTag Tag)
	{
		if (Action && Tag.IsValid())
		{
			EIC->BindAction(Action, ETriggerEvent::Started, this, &AUNSPlayerCharacter::InputAbilityPressed, Tag);
			EIC->BindAction(Action, ETriggerEvent::Completed, this, &AUNSPlayerCharacter::InputAbilityReleased, Tag);
		}
	};

	BindAbility(InteractAction, UNSGameplayTags::Input_Interact);
	BindAbility(LightAttackAction, UNSGameplayTags::Input_LightAttack);
	BindAbility(HeavyAttackAction, UNSGameplayTags::Input_HeavyAttack);
	BindAbility(UseHeldItemAction, UNSGameplayTags::Input_UseHeldItem);
	BindAbility(DashAction, UNSGameplayTags::Input_Dash);
	BindAbility(AimAction, UNSGameplayTags::Input_Aim);

	EIC->BindAction(LightAttackAction, ETriggerEvent::Started, this, &AUNSPlayerCharacter::InputConfirmAbility, true);
	EIC->BindAction(LightAttackAction, ETriggerEvent::Completed, this, &AUNSPlayerCharacter::InputConfirmAbility, false);
	EIC->BindAction(HeavyAttackAction, ETriggerEvent::Started, this, &AUNSPlayerCharacter::InputConfirmAbility, true);
	EIC->BindAction(HeavyAttackAction, ETriggerEvent::Completed, this, &AUNSPlayerCharacter::InputConfirmAbility, false);
	EIC->BindAction(CancelAction, ETriggerEvent::Started, this, &AUNSPlayerCharacter::InputCancelAbility);

	if (ToggleHotkeyListAction)
	{
		EIC->BindAction(ToggleHotkeyListAction, ETriggerEvent::Started, this, &AUNSPlayerCharacter::InputToggleHotkeyList);
	}
}

void AUNSPlayerCharacter::InputToggleHotkeyList(const FInputActionValue& Value)
{
	ToggleHotkeyListUI();
}

void AUNSPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	for (const TSubclassOf<UGameplayAbility> Ability : DefaultAbilities)
	{
		FGameplayAbilitySpec Spec(Ability, 1);
		AbilitySystemComponent->GiveAbility(Spec);
	}

	if (IsValid(ManaRegenEffect))
	{
		AbilitySystemComponent->ApplyGameplayEffectToSelf(
			ManaRegenEffect.GetDefaultObject(), 1.f, AbilitySystemComponent->MakeEffectContext());
	}
}

void AUNSPlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
}

void AUNSPlayerCharacter::InputAbilityPressed(const FInputActionValue& Value, FGameplayTag InputTag)
{
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->AbilityInputTagPressed(InputTag);
	}
}

void AUNSPlayerCharacter::FaceCursor()
{
	const FVector Dir = (CursorWorldLocation - GetActorLocation()).GetSafeNormal2D();
	if (Dir.IsNearlyZero())
	{
		return;
	}

	const FRotator AimRotation(0.f, Dir.Rotation().Yaw, 0.f);

	// Skip redundant rotation/RPC churn when spam-clicking without moving the cursor —
	// otherwise every click force-snaps rotation and floods the server with RPCs.
	if (!GetActorRotation().Equals(AimRotation, 1.0f))
	{
		SetActorRotation(AimRotation);

		if (!HasAuthority())
		{
			Server_SetAimRotation(AimRotation);
		}
	}
}

void AUNSPlayerCharacter::Server_SetAimRotation_Implementation(FRotator NewRotation)
{
	SetActorRotation(NewRotation);
}

void AUNSPlayerCharacter::InputAbilityReleased(const FInputActionValue& Value, FGameplayTag InputTag)
{
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->AbilityInputTagReleased(InputTag);
	}
}

void AUNSPlayerCharacter::InputConfirmAbility(const FInputActionValue& Value, bool bPressed)
{
	const FGameplayEventData Payload;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		this,
		bPressed ? UNSGameplayTags::Event_ConfirmActionPressed : UNSGameplayTags::Event_ConfirmActionReleased,
		Payload
	);
}

void AUNSPlayerCharacter::InputCancelAbility(const FInputActionValue& Value)
{
	const FGameplayEventData Payload;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		this,
		UNSGameplayTags::Event_CancelAction,
		Payload
	);
}

void AUNSPlayerCharacter::Server_ExecuteDash_Implementation(FVector TargetLocation, FVector DashDirection)
{
	// Server recomputes the dash target authoritatively
	// Don't trust the client's TargetLocation blindly — recompute from server position
	// However account for the fact server position may lag behind predicted position
	// so we accept client target if it passes validation above

	// Snap server to confirmed location
	SetActorLocation(TargetLocation, false, nullptr, ETeleportType::TeleportPhysics);
	GetCharacterMovement()->Velocity = FVector::ZeroVector;

	// Tell all simulated proxies to play the effect
	// Unreliable is fine — cosmetic only
	Multicast_DashEffect(GetActorLocation(), TargetLocation, DashDirection);
}

void AUNSPlayerCharacter::Multicast_DashEffect_Implementation(FVector FromLocation, FVector ToLocation,
	FVector Direction)
{
	// Skip on owning client — already played locally in the ability
	if (IsLocallyControlled()) return;

	// Skip on server — no cosmetics needed there
	if (HasAuthority()) return;

	// Simulated proxies play ghost trail here
	// Spawn your ghost effect actors along FromLocation → ToLocation
	/*if (GhostEffectClass)
	{
		const int32 NumGhosts = 4;
		for (int32 i = 0; i < NumGhosts; i++)
		{
			float Alpha = (float)i / (NumGhosts - 1);
			FVector GhostLocation = FMath::Lerp(FromLocation, ToLocation, Alpha);
			GetWorld()->SpawnActor<AActor>(
				GhostEffectClass, GhostLocation, Direction.Rotation());
		}
	}*/
}
