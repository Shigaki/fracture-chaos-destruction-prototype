// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/Waypoint/UNSWaypointBase.h"

#include "Net/UnrealNetwork.h"
#include "Systems/Waypoint/UNSWaypointEndpoint.h"
#include "Systems/Waypoint/UNSWaypointSettings.h"
#include "Systems/Waypoint/UNSWaypointSubsystem.h"

AUNSWaypointBase::AUNSWaypointBase()
{
    bReplicates = true;

    TriggerSphere = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerSphere"));
    SetRootComponent(TriggerSphere);
    TriggerSphere->SetSphereRadius(100.f);
    TriggerSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    TriggerSphere->OnComponentBeginOverlap.AddDynamic(this, &AUNSWaypointBase::OnOverlapBegin);
}

void AUNSWaypointBase::BeginPlay()
{
    Super::BeginPlay();

    if (HasAuthority())
    {
        if (UUNSWaypointSubsystem* WS = GetGameInstance()->GetSubsystem<UUNSWaypointSubsystem>())
        {
            WS->RegisterWaypoint(this);
        }

        if (bStartsAvailable)
        {
            CurrentState = EWaypointState::Available;
        }
    }
}

void AUNSWaypointBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (HasAuthority())
    {
        if (UUNSWaypointSubsystem* WS = GetGameInstance()->GetSubsystem<UUNSWaypointSubsystem>())
        {
            WS->UnregisterWaypoint(this);
        }
    }

    GetWorldTimerManager().ClearTimer(GraceTimerHandle);

    Super::EndPlay(EndPlayReason);
}

void AUNSWaypointBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AUNSWaypointBase, CurrentState);
}

void AUNSWaypointBase::Server_HandleTeleport_Implementation(APlayerController* Interactor)
{
    if (!HasAuthority())
    {
        return;
    }

    if (!IsValid(Interactor) || !Interactor->GetPawn())
    {
        return;
    }

    if (CurrentState != EWaypointState::Available)
    {
        return;
    }

    if (DestinationLevel.IsNull() && !ValidateEndpoint())
    {
        return;
    }

    if (GetWorld()->IsInSeamlessTravel())
    {
        return;
    }

    switch (const UUNSWaypointSettings* WaypointSettings = GetDefault<UUNSWaypointSettings>();
        WaypointSettings->WaypointMode)
    {
        case EWaypointMode::SelfOnly:
        {
            TeleportSingle(Interactor);
            break;
        }

        case EWaypointMode::AllPlayers:
        {
            const UUNSWaypointSubsystem* WaypointSubsystem = GetGameInstance()->GetSubsystem<UUNSWaypointSubsystem>();
            if (!IsValid(WaypointSubsystem))
            {
                UE_LOG(LogActor, Warning, TEXT("%hs: WaypointSubsystem is invalid"), __FUNCTION__);
                return;
            }

            if (WaypointSubsystem->GetCurrentPartySize() > 1)
            {
                /*CurrentState = EWaypointState::Activating;
                OnRep_WaypointState();

                StartGraceTimer();*/
                TeleportAll();
                break;
            }
            else
            {
                TeleportSingle(Interactor);
                break;
            }
        }
    }
}

void AUNSWaypointBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!HasAuthority() || CurrentState != EWaypointState::Available)
    {
        return;
    }
    
    if (!IsValid(OtherActor))
    {
        return;
    }

    const APawn* Pawn = Cast<APawn>(OtherActor);
    if (!IsValid(Pawn))
    {
        return;
    }
    
    APlayerController* PC = Cast<APlayerController>(Pawn->GetController());
    if (!IsValid(PC))
    {
        return;
    }

    Server_HandleTeleport(PC);
}
void AUNSWaypointBase::OnRep_WaypointState()
{
    // Hook for UI / VFX if needed later
}

void AUNSWaypointBase::StartGraceTimer()
{
    if (!HasAuthority())
    {
        return;
    }

    const UUNSWaypointSettings* WaypointSettings = GetDefault<UUNSWaypointSettings>();
    
    GetWorldTimerManager().SetTimer(
        GraceTimerHandle,
        this,
        &AUNSWaypointBase::OnGraceTimerExpired,
        WaypointSettings->PartyGracePeriod,
        false
    );
}

void AUNSWaypointBase::OnGraceTimerExpired()
{
    GetWorldTimerManager().ClearTimer(GraceTimerHandle);
    TeleportAll();
}

void AUNSWaypointBase::TeleportAll()
{
    const UUNSWaypointSubsystem* WaypointSubsystem = GetGameInstance()->GetSubsystem<UUNSWaypointSubsystem>();
    if (!IsValid(WaypointSubsystem))
    {
        UE_LOG(LogActor, Warning, TEXT("%hs: WaypointSubsystem is invalid"), __FUNCTION__);
        return;
    }
    
    TArray<APlayerController*> PartyMembers = WaypointSubsystem->GetCurrentParty();

    TArray<APawn*> Pawns;
    for (const APlayerController* PC : PartyMembers)
    {
        if (!IsValid(PC))
        {
            continue;
        }
        
        APawn* Pawn = PC->GetPawn();
        if (!IsValid(Pawn))
        {
            continue;
        }
        
        Pawns.Add(Pawn);
    }

    ExecuteTeleport(Pawns);

    if (const UUNSWaypointSettings* WaypointSettings = GetDefault<UUNSWaypointSettings>();
        WaypointSettings->bAutoDisableWaypointOnUsage)
    {
        CurrentState = EWaypointState::Used;
    }
    else
    {
        CurrentState = EWaypointState::Available;
    }
    OnRep_WaypointState();

}

void AUNSWaypointBase::TeleportSingle(const APlayerController* Target)
{
    if (!IsValid(Target))
    {
        return;
    }
    
    APawn* Pawn = Target->GetPawn();
    if (!IsValid(Pawn))
    {
        return;
    }
    
    ExecuteTeleport({ Pawn });

    if (const UUNSWaypointSettings* WaypointSettings = GetDefault<UUNSWaypointSettings>();
        WaypointSettings->bAutoDisableWaypointOnUsage)
    {
        CurrentState = EWaypointState::Used;
    }
    else
    {
        CurrentState = EWaypointState::Available;
    }
    OnRep_WaypointState();
}

void AUNSWaypointBase::ExecuteTeleport(const TArray<APawn*>& Pawns)
{
    // Cross-level travel — no endpoint needed
    if (!DestinationLevel.IsNull())
    {
        if (GetWorld()->IsInSeamlessTravel())
        {
            return;
        }

        GetWorld()->ServerTravel(DestinationLevel.ToString());
        return;
    }

    // Same-level teleport
    if (!ValidateEndpoint())
    {
        return;
    }

    const FTransform BaseTransform = Endpoint->GetSpawnTransform();
    const FVector RightVector = BaseTransform.GetRotation().GetRightVector();

    for (int32 i = 0; i < Pawns.Num(); ++i)
    {
        APawn* Pawn = Pawns[i];
        if (!IsValid(Pawn))
        {
            continue;
        }

        const FVector Offset = RightVector * (i * 100.f);

        Pawn->SetActorLocation(
            BaseTransform.GetLocation() + Offset,
            false,
            nullptr,
            ETeleportType::TeleportPhysics
        );

        Pawn->SetActorRotation(BaseTransform.GetRotation());
    }
}

void AUNSWaypointBase::SetAvailable()
{
    if (HasAuthority() && CurrentState == EWaypointState::Locked)
    {
        CurrentState = EWaypointState::Available;
        OnRep_WaypointState();
    }
}

bool AUNSWaypointBase::ValidateEndpoint() const
{
    if (!IsValid(Endpoint))
    {
        UE_LOG(LogTemp, Error, TEXT("Waypoint [%s]: Endpoint is invalid"), *GetName());
        return false;
    }

    return true;
}
