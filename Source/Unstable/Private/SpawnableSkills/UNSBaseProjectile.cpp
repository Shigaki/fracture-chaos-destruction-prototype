// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnableSkills/UNSBaseProjectile.h"

#include "AbilitySystemComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Helpers/UNSCombatLibrary.h"


AUNSBaseProjectile::AUNSBaseProjectile()
{
    bReplicates = true;
    SetReplicatingMovement(true);

    CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
    CollisionComp->SetSphereRadius(16.0f);
    CollisionComp->SetCollisionProfileName(TEXT("Projectile"));
    RootComponent = CollisionComp;

    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->InitialSpeed = 2000.0f;
    ProjectileMovement->MaxSpeed = 2000.0f;
    ProjectileMovement->bRotationFollowsVelocity = true;
    ProjectileMovement->bShouldBounce = false;
}

void AUNSBaseProjectile::BeginPlay()
{
    Super::BeginPlay();

    // Only server detects hits — clients see cosmetic travel
    if (HasAuthority())
    {
        CollisionComp->OnComponentHit.AddDynamic(this, &AUNSBaseProjectile::HandleHit);
    }
}

void AUNSBaseProjectile::Init(AController* InController, TSubclassOf<UGameplayEffect> InDamageEffect, float InImpactForce)
{
    InstigatingController = InController;
    DamageEffectClass = InDamageEffect;
    ImpactForce = InImpactForce;
}

void AUNSBaseProjectile::HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    if (!HasAuthority())
    {
        return;
    }

    if (!IsValid(OtherActor) || OtherActor == GetOwner())
    {
        return;
    }
    
    // Route to virtual — subclass can override for special behavior
    OnProjectileHit(HitComponent, OtherActor, OtherComp, NormalImpulse, Hit);
}

void AUNSBaseProjectile::OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    // Default: route hit through combat library then destroy
    UAbilitySystemComponent* InstigatorASC = nullptr;
    if (InstigatingController)
    {
        if (const APawn* Pawn = InstigatingController->GetPawn())
        {
            InstigatorASC = Pawn->FindComponentByClass<UAbilitySystemComponent>();
        }
    }

    FVector ImpactDir = GetActorForwardVector();
    ImpactDir.Z = 0.0f;
    ImpactDir.Normalize();

    // Rebuild HitResult with correct direction
    FHitResult DirectionalHit = Hit;
    DirectionalHit.ImpactNormal = -ImpactDir;

    UUNSCombatLibrary::RouteHit(
        OtherActor,
        DirectionalHit,
        ImpactForce,
        GetOwner(),
        DamageEffectClass,
        InstigatorASC
    );

    Destroy();
}