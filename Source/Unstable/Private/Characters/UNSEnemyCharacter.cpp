// Fill out your copyright notice in the Description page of Project Settings.

#include "Characters/UNSEnemyCharacter.h"

#include "Net/UnrealNetwork.h"
#include "UNSGameplayTags.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Systems/AbilitySystem/UNSAttributeSet.h"
#include "Systems/Combat/UNSMeleeHitDetector.h"
#include "Controllers/UNSEnemyAIController.h"
#include "Systems/AbilitySystem/UNSAbilitySystemComponent.h"
#include "Data/UNSEnemyData.h"
#include "Core/UNSGameMode.h"

AUNSEnemyCharacter::AUNSEnemyCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	MeleeHitDetector = CreateDefaultSubobject<UNSMeleeHitDetector>("MeleeHitDetector");

	DeathGeometryCollection = CreateDefaultSubobject<UGeometryCollectionComponent>("DeathGeometryCollection");
	DeathGeometryCollection->SetupAttachment(GetMesh());
	DeathGeometryCollection->SetVisibility(false);
	DeathGeometryCollection->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// AUNSEnemyAIController disables its own Tick, so ControlRotation (used by the
	// engine-default bUseControllerRotationYaw) never updates. Face movement directly
	// via the movement component instead so the enemy turns toward its move goal.
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
}

void AUNSEnemyCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!HasAuthority() || !EnemyData) return;

	if (EnemyData->PrimaryAbilityClass)
	{
		FGameplayAbilitySpec Spec(EnemyData->PrimaryAbilityClass, 1);
		PrimaryAbilityHandle = AbilitySystemComponent->GiveAbility(Spec);
	}

	if (EnemyData->SecondaryAbilityClass)
	{
		FGameplayAbilitySpec Spec(EnemyData->SecondaryAbilityClass, 1);
		SecondaryAbilityHandle = AbilitySystemComponent->GiveAbility(Spec);
	}

	// Override attribute base values set by DefaultAttributesEffect
	AttributeSet->InitMaxHealth(EnemyData->MaxHealth);
	AttributeSet->InitHealth(EnemyData->MaxHealth);
	AttributeSet->InitMoveSpeed(EnemyData->MoveSpeed);
}

void AUNSEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Wire up the geometry collection asset from the DA so Multicast_OnDeath can detect it
	if (EnemyData && EnemyData->DeathGeometryCollection)
	{
		DeathGeometryCollection->SetRestCollection(EnemyData->DeathGeometryCollection);
	}

	if (HasAuthority())
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
			UUNSAttributeSet::GetHealthAttribute()
		).AddUObject(this, &AUNSEnemyCharacter::OnHealthChanged);
	}
}

void AUNSEnemyCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AUNSEnemyCharacter, CurrentTarget);
}

void AUNSEnemyCharacter::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	if (bIsDead)
	{
		return;
	}

	UE_LOG(LogTemp, Display, TEXT("Current Health: %f"), AttributeSet->GetHealth());

	if (Data.NewValue <= 0.f)
	{
		Die();
	}
}

void AUNSEnemyCharacter::Die()
{
	if (!HasAuthority() || bIsDead) return;
	bIsDead = true;

	AbilitySystemComponent->AddLooseGameplayTag(UNSGameplayTags::State_Dead);
	AbilitySystemComponent->CancelAllAbilities();

	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();

	NotifyControllerOfDeath();
	Multicast_OnDeath(PendingDeathImpulseDir);

	SetLifeSpan(EnemyData ? EnemyData->DeathLifespan : 5.f);

	if (AUNSGameMode* GM = GetWorld()->GetAuthGameMode<AUNSGameMode>())
	{
		GM->NotifyEnemyDied();
	}
}

void AUNSEnemyCharacter::NotifyControllerOfDeath()
{
	if (AUNSEnemyAIController* AICtrl = Cast<AUNSEnemyAIController>(GetController()))
	{
		AICtrl->NotifyDeath();
	}
}

void AUNSEnemyCharacter::Multicast_OnDeath_Implementation(FVector ImpactDirection)
{
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	const bool bHasChaosBody = IsValid(DeathGeometryCollection) &&
		DeathGeometryCollection->GetRestCollection() != nullptr;

	if (bHasChaosBody)
	{
		GetMesh()->SetVisibility(false);
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		// Start simulation one tick before showing — Chaos needs one physics tick
		// to begin breaking clusters, so revealing on the next tick hides the intact frame.
		DeathGeometryCollection->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		DeathGeometryCollection->SetSimulatePhysics(true);

		// Apply hit-direction impulse so fragments scatter away from the attacker
		DeathGeometryCollection->ApplyBreakingLinearVelocity(
			0, ImpactDirection * DeathImpulseStrength + FVector(0.f, 0.f, 400.f));
		DeathGeometryCollection->ApplyBreakingAngularVelocity(
			0, FVector(FMath::RandRange(-1.f, 1.f), FMath::RandRange(-1.f, 1.f), 0.f) * 3.f);

		GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			if (IsValid(DeathGeometryCollection))
			{
				DeathGeometryCollection->SetVisibility(true);
			}
		}));
	}
	else
	{
		// Ragdoll fallback — used when no geometry collection asset is assigned in EnemyData
		GetMesh()->SetCollisionProfileName(FName("Ragdoll"));
		GetMesh()->SetSimulatePhysics(true);
	}
}
