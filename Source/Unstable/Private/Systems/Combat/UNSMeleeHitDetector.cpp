// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/Combat/UNSMeleeHitDetector.h"

#include "UNSConsoleVariableManager.h"
#include "Characters/UNSCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Engine/OverlapResult.h"
#include "Systems/AbilitySystem/UNSAbilitySystemComponent.h"
#include "Systems/Combat/UNSAttackData.h"
#include "Systems/Combat/UNSEnemyAttackData.h"


UNSMeleeHitDetector::UNSMeleeHitDetector()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UNSMeleeHitDetector::BeginPlay()
{
    Super::BeginPlay();

    QueryParams.AddIgnoredActor(GetOwner());
}

void UNSMeleeHitDetector::StartSwing(FVector SwingDirection, const FNSAttackStep& Step, float Duration)
{
    // Flatten to XY for top-down
    SwingDirection.Z = 0.0f;
    if (!SwingDirection.Normalize())
    {
        return;
    }

    if (UAbilitySystemComponent* ASC = GetOwner<AUNSCharacter>()->GetAbilitySystemComponent();
    IsValid(ASC))
    {
        CachedActiveHitTags = Step.ActiveHitTags;
        ASC->AddLooseGameplayTags(CachedActiveHitTags);
    }

    SwingOriginDirection = SwingDirection;
    SwingArcDegrees = Step.SwingArcDegrees;
    SwingRadius = Step.SwingRadius;
    ImpactForce = Step.ImpactForce;

    SwingDuration = FMath::Max(Duration, 0.05f);

    SwingElapsed = 0.0f;
    HitActorsThisSwing.Empty();
    bSwingActive = true;

    SetComponentTickEnabled(true);
}

void UNSMeleeHitDetector::StartSwing(FVector SwingDirection, const FNSEnemyAttackStep& Step)
{
    SwingDirection.Z = 0.0f;
    if (!SwingDirection.Normalize())
    {
        return;
    }

    SwingOriginDirection = SwingDirection;
    SwingArcDegrees = Step.SwingArcDegrees;
    SwingRadius = Step.SwingRadius;
    ImpactForce = Step.ImpactForce;

    SwingDuration = FMath::Max(Step.HitWindowEnd - Step.HitWindowStart, 0.05f);

    SwingElapsed = 0.0f;
    HitActorsThisSwing.Empty();
    bSwingActive = true;

    SetComponentTickEnabled(true);
}

void UNSMeleeHitDetector::EndSwing()
{
    if (UAbilitySystemComponent* ASC = GetOwner<AUNSCharacter>()->GetAbilitySystemComponent();
    IsValid(ASC))
    {
        ASC->RemoveLooseGameplayTags(CachedActiveHitTags);
        CachedActiveHitTags = FGameplayTagContainer();
    }
    
    bSwingActive = false;
    SetComponentTickEnabled(false);
    HitActorsThisSwing.Empty();
}

void UNSMeleeHitDetector::TickComponent(
    float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!bSwingActive)
    {
        return;
    }
    
    SwingElapsed += DeltaTime;
    const float Progress = FMath::Clamp(SwingElapsed / SwingDuration, 0.0f, 1.0f);

    PerformSwingStep(Progress);

    if (SwingElapsed >= SwingDuration)
    {
        EndSwing();
    }
}

void UNSMeleeHitDetector::PerformInstantSwing(FVector Direction, float ArcDegrees, float Radius, float Force, const FGameplayTagContainer& HitTags)
{
    const AActor* Owner = GetOwner();
    if (!Owner || !Owner->HasAuthority())
    {
        return;
    }

    Direction.Z = 0.0f;
    if (!Direction.Normalize())
    {
        return;
    }

    UAbilitySystemComponent* ASC = nullptr;
    if (AUNSCharacter* Char = GetOwner<AUNSCharacter>())
    {
        ASC = Char->GetAbilitySystemComponent();
    }
    if (IsValid(ASC) && !HitTags.IsEmpty())
    {
        ASC->AddLooseGameplayTags(HitTags);
    }

    HitActorsThisSwing.Empty();

    const FVector OwnerLocation = Owner->GetActorLocation();
    const float HalfArcRad = FMath::DegreesToRadians(ArcDegrees * 0.5f);

    float CapsuleRadius = 0.f;
    if (const ACharacter* OwnerChar = Cast<ACharacter>(Owner))
    {
        CapsuleRadius = OwnerChar->GetCapsuleComponent()->GetScaledCapsuleRadius();
    }
    const FVector SweepOrigin = OwnerLocation + (Direction * CapsuleRadius);

    if (CVarCombatDebug.GetValueOnGameThread())
    {
        DrawDebugSphere(GetWorld(), SweepOrigin, Radius, 24, FColor::Cyan, false, 2.0f);
    }

    TArray<FOverlapResult> Overlaps;
    GetWorld()->OverlapMultiByObjectType(
        Overlaps,
        SweepOrigin,
        FQuat::Identity,
        FCollisionObjectQueryParams(HittableObjectTypes),
        FCollisionShape::MakeSphere(Radius),
        QueryParams
    );

    for (const FOverlapResult& Overlap : Overlaps)
    {
        AActor* HitActor = Overlap.GetActor();
        if (!HitActor || HitActorsThisSwing.Contains(HitActor))
        {
            continue;
        }

        const FVector ToActor = (HitActor->GetActorLocation() - SweepOrigin).GetSafeNormal2D();
        if (FMath::Acos(FVector::DotProduct(Direction, ToActor)) > HalfArcRad)
        {
            continue;
        }

        HitActorsThisSwing.Add(HitActor);

        FHitResult HitResult;
        HitResult.HitObjectHandle = FActorInstanceHandle(HitActor);
        HitResult.ImpactPoint = HitActor->GetActorLocation();
        HitResult.ImpactNormal = -Direction;
        HitResult.Item = Overlap.ItemIndex;

        OnMeleeHit.Broadcast(HitActor, HitResult);
    }

    if (IsValid(ASC) && !HitTags.IsEmpty())
    {
        ASC->RemoveLooseGameplayTags(HitTags);
    }

    HitActorsThisSwing.Empty();
}

void UNSMeleeHitDetector::PerformSwingStep(float NormalizedProgress)
{
    // Only run on server — damage is authoritative
    // Clients see the animation, server detects hits
    const AActor* Owner = GetOwner();
    if (!Owner || !Owner->HasAuthority())
    {
        return;
    }

    const FVector OwnerLocation = Owner->GetActorLocation();

    float CapsuleRadius = 0.f;
    if (const ACharacter* OwnerChar = Cast<ACharacter>(Owner))
    {
        CapsuleRadius = OwnerChar->GetCapsuleComponent()->GetScaledCapsuleRadius();
    }

    const float HalfArc = SwingArcDegrees * 0.5f;
    const float CurrentAngle = FMath::Lerp(-HalfArc, HalfArc, NormalizedProgress);
    const FVector StepDirection = SwingOriginDirection.RotateAngleAxis(CurrentAngle, FVector::UpVector);
    const FVector SweepCenter = OwnerLocation + (StepDirection * CapsuleRadius);

    if (CVarCombatDebug.GetValueOnGameThread())
    {
        DrawDebugSphere(
         GetWorld(),
         SweepCenter,
         SwingRadius,
         24,
         FColor::Green,
         false,
         2.0f
     );
    }

    TArray<FOverlapResult> Overlaps;
    GetWorld()->OverlapMultiByObjectType(
        Overlaps,
        SweepCenter,
        FQuat::Identity,
        FCollisionObjectQueryParams(HittableObjectTypes),
        FCollisionShape::MakeSphere(SwingRadius),
        QueryParams
    );
    
    for (const FOverlapResult& Overlap : Overlaps)
    {
        AActor* HitActor = Overlap.GetActor();
        if (!HitActor)
        {
            continue;
        }
        
        // Skip already-hit actors this swing
        if (HitActorsThisSwing.Contains(HitActor))
        {
            continue;
        }

        HitActorsThisSwing.Add(HitActor);

        // Build minimal hit result for downstream routing
        FHitResult HitResult;
        HitResult.HitObjectHandle = FActorInstanceHandle(HitActor);
        HitResult.ImpactPoint = SweepCenter;
        HitResult.ImpactNormal = -StepDirection;
        HitResult.Item = Overlap.ItemIndex; // GC chunk index for destructibles

        OnMeleeHit.Broadcast(HitActor, HitResult);
    }
}