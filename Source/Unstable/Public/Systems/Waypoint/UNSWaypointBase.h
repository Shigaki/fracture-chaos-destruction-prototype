// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UNSWaypointEnums.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "UNSWaypointBase.generated.h"

class AUNSWaypointEndpoint;

UCLASS(Abstract, Blueprintable)
class UNSTABLE_API AUNSWaypointBase : public AActor
{
    GENERATED_BODY()

    public:
        AUNSWaypointBase();

        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waypoint")
        TObjectPtr<USphereComponent> TriggerSphere;
        
        UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Waypoint|Destination")
        TObjectPtr<AUNSWaypointEndpoint> Endpoint;

        UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Waypoint|Destination")
        FSoftObjectPath DestinationLevel;

        UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waypoint|Config")
        bool bStartsAvailable = true;

        UFUNCTION(BlueprintCallable, Category = "Waypoint")
        void SetAvailable();

    protected:
        UPROPERTY(ReplicatedUsing = OnRep_WaypointState)
        EWaypointState CurrentState = EWaypointState::Locked;

        FTimerHandle GraceTimerHandle;

        virtual void BeginPlay() override;
        virtual void EndPlay(EEndPlayReason::Type EndPlayReason) override;
        virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

        UFUNCTION()
        void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                            UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                            bool bFromSweep, const FHitResult& SweepResult);

        UFUNCTION(Server, Reliable)
        void Server_HandleTeleport(APlayerController* Interactor);

        UFUNCTION()
        void TeleportAll();

        UFUNCTION()
        void TeleportSingle(const APlayerController* Target);

        UFUNCTION()
        void OnRep_WaypointState();

        void StartGraceTimer();
        void OnGraceTimerExpired();
        void ExecuteTeleport(const TArray<APawn*>& Pawns);
        bool ValidateEndpoint() const;
};
