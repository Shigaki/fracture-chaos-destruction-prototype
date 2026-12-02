// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/ChaosDestruction/Actors/UNSDestructibleActor.h"

#include "Net/UnrealNetwork.h"
#include "TimerManager.h"
#include "Helpers/UNSCombatLibrary.h"
#include "UNSConsoleVariableManager.h"
#include "Engine/OverlapResult.h"

AUNSDestructibleActor::AUNSDestructibleActor()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;

    GeometryCollectionComp = CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("GeometryCollection"));
    RootComponent = GeometryCollectionComp;

    GeometryCollectionComp->SetPerLevelCollisionProfileNames(LevelCollisionProfileNames);

    GeometryCollectionComp->SetEnableReplication(true);

    // Stop replicating leaves below given level
    // Level 0 = root cluster, Level 1 = main chunks, Level 2 = small leaves
    GeometryCollectionComp->SetReplicationAbandonAfterLevel(1);

    // Only correct position/velocity for top-level clusters
    // Leaves simulate locally on clients after initial break velocity
    GeometryCollectionComp->SetReplicationMaxPositionAndVelocityCorrectionLevel(1);
}

void AUNSDestructibleActor::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AUNSDestructibleActor, bHasBroken);
    DOREPLIFETIME(AUNSDestructibleActor, ReplicatedImpactDirection);
    DOREPLIFETIME(AUNSDestructibleActor, ReplicatedImpactPoint);
    DOREPLIFETIME(AUNSDestructibleActor, ReplicatedHitItemIndex);
}

void AUNSDestructibleActor::BeginPlay()
{
    Super::BeginPlay();

    if (HasAuthority() && !bBreakEventBound)
    {
        GeometryCollectionComp->OnChaosBreakEvent.AddDynamic(this, &AUNSDestructibleActor::OnBreakEvent);
        bBreakEventBound = true;
    }
}

void AUNSDestructibleActor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    
    for (FActiveDebris& Debris : ActiveDebrisList)
    {
        if (!Debris.bActive) continue;
        
        Debris.LifeRemaining -= DeltaSeconds;
        Debris.Velocity.Z    -= 980.f * DeltaSeconds;
        Debris.Location      += Debris.Velocity * DeltaSeconds;

        if (CVarChaosDestructionDebug.GetValueOnGameThread())
        {
            DrawDebugSphere(GetWorld(), Debris.Location, Debris.Radius, 16,
                            FColor::Yellow, false, 0.f, 0, 1.f);
        }

        const bool bMovingDown = Debris.Velocity.Z < 0.f;
        bool bHitGround = false;

        if (bMovingDown)
        {
            FHitResult GroundHit;
            bHitGround = GetWorld()->LineTraceSingleByChannel(
                GroundHit,
                Debris.Location + FVector(0, 0, 10.f),
                Debris.Location - FVector(0, 0, Debris.Radius),
                ECC_WorldStatic
            );
        }

        if (bHitGround || Debris.LifeRemaining <= 0.f)
        {
            Debris.bActive = false;
            continue;
        }

        // Overlap check
        TArray<FOverlapResult> Overlaps;
        GetWorld()->OverlapMultiByObjectType(
            Overlaps, Debris.Location, FQuat::Identity,
            FCollisionObjectQueryParams(ECC_Pawn),
            FCollisionShape::MakeSphere(Debris.Radius)
        );

        for (FOverlapResult& Overlap : Overlaps)
        {
            AActor* HitActor = Overlap.GetActor();
            if (HitActor && !Debris.DamagedActors.Contains(HitActor))
            {
                UUNSCombatLibrary::ApplyWorldDamage(HitActor, this, DebrisDamageEffect);
                Debris.DamagedActors.Add(HitActor);
            }
        }
    }

    ActiveDebrisList.RemoveAll([](const FActiveDebris& Debris)
    {
        return !Debris.bActive;
    });
}

void AUNSDestructibleActor::ReceiveImpact(FVector HitDirection, FVector HitPoint, float ImpactForce, int32 HitItemIndex)
{
    if (!HasAuthority())
    {
        return;
    }
    
    if (bHasBroken)
    {
        return;
    }
    
    // Flatten to XY — top-down game, Z impact direction irrelevant
    HitDirection.Z = 0.0f;
    if (!HitDirection.Normalize())
    {
        return; // zero vector guard
    }
    
    ExecuteBreak(HitDirection, HitPoint, HitItemIndex);
}

void AUNSDestructibleActor::ExecuteBreak(FVector HitDirection, FVector HitPoint, int32 HitItemIndex)
{
    bHasBroken = true;
    ReplicatedImpactDirection = HitDirection;
    ReplicatedImpactPoint = HitPoint;
    ReplicatedHitItemIndex = HitItemIndex;

    // Apply strain to trigger the Chaos break
    // PropagationDepth=1 propagates to immediate children
    // PropagationFactor=0.5 halves strain at each level
    GeometryCollectionComp->ApplyExternalStrain(
        HitItemIndex,
        HitPoint,
        BreakRadius,            // radius
        1,                      // PropagationDepth
        .5f,                    // PropagationFactor
        BreakStrain             // Strain amount — must exceed DamageThreshold
    );    

    // Apply directional impulse to broken chunks
    ApplyDirectionalImpulse(HitDirection, HitPoint, HitItemIndex);

}

void AUNSDestructibleActor::ApplyDirectionalImpulse(FVector HitDirection, FVector HitPoint, int32 HitItemIndex)
{
    if (CVarChaosDestructionDebug.GetValueOnGameThread())
    {
        DrawDebugLine(GetWorld(), HitPoint, HitPoint + HitDirection * BreakImpulseStrength, FColor::Blue, false, 1.0f, 0, 1.0f);
    }
    
    GeometryCollectionComp->ApplyBreakingLinearVelocity(HitItemIndex, HitDirection * BreakImpulseStrength + FVector(0.f, 0.f, 500.f));
    GeometryCollectionComp->ApplyBreakingAngularVelocity(
        HitItemIndex,
        FVector(
            FMath::RandRange(-1.f, 1.f),
            FMath::RandRange(-1.f, 1.f),
            0.f          // no Z spin — keeps top-down readable
        ) * 4.0f);
}

void AUNSDestructibleActor::OnRep_BrokenState()
{
    // Fires on clients when bHasBroken replicates
    // At this point ReplicatedImpactDirection and Point are also valid
    if (bHasBroken)
    {
        // Client applies same directional impulse locally
        // GC replication handles break state — we just add the visual direction
        ApplyDirectionalImpulse(ReplicatedImpactDirection, ReplicatedImpactPoint, ReplicatedHitItemIndex);
    }
}

void AUNSDestructibleActor::OnBreakEvent(const FChaosBreakEvent& BreakEvent)
{
    // Server only — collect chunk data for proxy spawn
    if (!HasAuthority())
    {
        return;
    }
    
    // BreakEvent gives us: Location, Velocity, Mass, BoundingBox, Component

    // Spawn a temporary overlap sphere at the break location
    // that travels with the debris and damages enemies it touches
    FVector DebrisLocation = BreakEvent.Location;
    FVector DebrisVelocity = BreakEvent.Velocity;

    // Use a sphere trace each tick for a short duration
    // tracked via a simple struct
    FActiveDebris NewDebris;
    NewDebris.Location      = DebrisLocation;
    NewDebris.Velocity      = DebrisVelocity;
    NewDebris.Radius        = FMath::Min(BreakEvent.Extents.X, BreakEvent.Extents.Y);
    NewDebris.LifeRemaining = 5.0f;
    NewDebris.bActive       = true;

    ActiveDebrisList.Add(NewDebris);
}