// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/UNSCharacter.h"

#include "CMC/UNSMovementComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Systems/AbilitySystem/UNSAbilitySystemComponent.h"
#include "Systems/AbilitySystem/UNSAttributeSet.h"
#include "Systems/AbilitySystem/Effects/UNSDefaultAttributesEffect.h"
#include "Systems/Combat/UNSHitstopComponent.h"


AUNSCharacter::AUNSCharacter(const FObjectInitializer& ObjectInitializer) :
	Super(ObjectInitializer.SetDefaultSubobjectClass<UUNSMovementComponent>(CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;

	AbilitySystemComponent = CreateDefaultSubobject<UUNSAbilitySystemComponent>(TEXT("ASC"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UUNSAttributeSet>("AttributeSet");
	HitstopComponent = CreateDefaultSubobject<UUNSHitstopComponent>(TEXT("HitstopComponent"));

	DefaultAttributesEffect = UUNSDefaultAttributesEffect::StaticClass();
}

void AUNSCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	
	if (IsValid(DefaultAttributesEffect))
	{
		AbilitySystemComponent->ApplyGameplayEffectToSelf(DefaultAttributesEffect.GetDefaultObject(), 1.f, AbilitySystemComponent->MakeEffectContext());
	}
	
}

void AUNSCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AUNSCharacter::Multicast_ShowDamageNumber_Implementation(const float Amount, const FVector WorldLocation, const EUNSDamageType DamageType)
{
	if (!IsValid(DamageNumberActorClass))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] DamageNumberActorClass is not set"), *FString(__FUNCTION__));
		return;
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AUNSDamageNumberActor* Actor = GetWorld()->SpawnActor<AUNSDamageNumberActor>(
		DamageNumberActorClass, WorldLocation, FRotator::ZeroRotator, Params);

	if (IsValid(Actor))
	{
		TWeakObjectPtr<AUNSDamageNumberActor> WeakActor(Actor);
		GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateWeakLambda(this,
			[WeakActor, Amount, DamageType]()
			{
				if (WeakActor.IsValid())
				{
					WeakActor->Init(Amount, DamageType);
				}
			}));
	}
}

void AUNSCharacter::Multicast_TriggerHitstop_Implementation(float Duration)
{
	if (IsValid(HitstopComponent))
	{
		HitstopComponent->TriggerHitstop(Duration);
	}
}

#pragma region Ability System
UAbilitySystemComponent* AUNSCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
#pragma endregion Ability System
