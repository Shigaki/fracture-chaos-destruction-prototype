// Fill out your copyright notice in the Description page of Project Settings.

#include "Controllers/UNSEnemyAIController.h"

#include "NavigationSystem.h"
#include "AbilitySystemComponent.h"
#include "Characters/UNSEnemyCharacter.h"
#include "Data/UNSEnemyData.h"
#include "Runtime/AIModule/Classes/Perception/AIPerceptionComponent.h"
#include "Runtime/AIModule/Classes/Perception/AISenseConfig_Sight.h"

AUNSEnemyAIController::AUNSEnemyAIController()
{
	Perception = CreateDefaultSubobject<UAIPerceptionComponent>("Perception");

	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>("SightConfig");
	SightConfig->SightRadius = 2000.f;
	SightConfig->LoseSightRadius = 2500.f;
	SightConfig->PeripheralVisionAngleDegrees = 80.f;
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

	Perception->ConfigureSense(*SightConfig);
	Perception->SetDominantSense(SightConfig->GetSenseImplementation());

	PrimaryActorTick.bCanEverTick = false;
}

void AUNSEnemyAIController::BeginPlay()
{
	Super::BeginPlay();
	Perception->OnTargetPerceptionUpdated.AddDynamic(this, &AUNSEnemyAIController::OnTargetDetected);
}

void AUNSEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	EnemyPawn = Cast<AUNSEnemyCharacter>(InPawn);
	if (!IsValid(EnemyPawn))
	{
		return;
	}
	
	SpawnLocation = EnemyPawn->GetActorLocation();

	// Override perception defaults with per-enemy values from the DA
	if (const UUNSEnemyData* Data = EnemyPawn->EnemyData)
	{
		SightConfig->SightRadius = Data->SightRadius;
		SightConfig->LoseSightRadius = Data->LoseSightRadius;
		SightConfig->PeripheralVisionAngleDegrees = Data->PeripheralVisionAngleDegrees;
		Perception->ConfigureSense(*SightConfig);
		Perception->RequestStimuliListenerUpdate();
	}

	if (UAbilitySystemComponent* ASC = EnemyPawn->GetAbilitySystemComponent())
	{
		ASC->OnAbilityEnded.AddUObject(this, &AUNSEnemyAIController::OnAbilityEnded);
	}

	TransitionTo(EEnemyAIState::Wander);
}

void AUNSEnemyAIController::OnUnPossess()
{
	GetWorldTimerManager().ClearTimer(ChaseTickTimer);
	GetWorldTimerManager().ClearTimer(WanderWaitTimer);
	GetWorldTimerManager().ClearTimer(RepositionPollTimer);
	GetWorldTimerManager().ClearTimer(PostAttackTimer);

	if (IsValid(EnemyPawn))
	{
		if (UAbilitySystemComponent* ASC = EnemyPawn->GetAbilitySystemComponent())
		{
			ASC->OnAbilityEnded.RemoveAll(this);
		}
	}

	EnemyPawn = nullptr;
	Super::OnUnPossess();
}

void AUNSEnemyAIController::NotifyDeath()
{
	TransitionTo(EEnemyAIState::Dead);
	ClearFocus(EAIFocusPriority::Gameplay);
}

// ─── State Machine ────────────────────────────────────────────────────────────

void AUNSEnemyAIController::TransitionTo(const EEnemyAIState NewState)
{
	GetWorldTimerManager().ClearTimer(ChaseTickTimer);
	GetWorldTimerManager().ClearTimer(WanderWaitTimer);
	GetWorldTimerManager().ClearTimer(RepositionPollTimer);
	GetWorldTimerManager().ClearTimer(PostAttackTimer);

	CurrentState = NewState;

	switch (NewState)
	{
		case EEnemyAIState::Wander:
		StopMovement();
		PickNextWanderPoint();
		break;

		case EEnemyAIState::Chase:
		// Start polling immediately, then every 0.2s
		GetWorldTimerManager().SetTimer(ChaseTickTimer, this, &AUNSEnemyAIController::TickChase, 0.2f, true, 0.f);
		break;

		case EEnemyAIState::Attacking:
		StopMovement();
		break;

		case EEnemyAIState::Reposition:
		RepositionFromTarget();
		GetWorldTimerManager().SetTimer(RepositionPollTimer, this, &AUNSEnemyAIController::TickReposition, 0.2f, true, 0.2f);
		break;

		case EEnemyAIState::Dead:
		StopMovement();
		break;
	}
}

// ─── Wander ──────────────────────────────────────────────────────────────────

void AUNSEnemyAIController::PickNextWanderPoint()
{
	if (!IsValid(EnemyPawn))
	{
		return;
	}
	
	const UUNSEnemyData* Data = EnemyPawn->EnemyData;
	const float Radius = Data ? Data->WanderRadius : 600.f;
	const float WaitTime = Data ? Data->WanderWaitTime : 2.f;

	const UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!IsValid(NavSys))
	{
		return;
	}

	if (FNavLocation RandomPoint;
		NavSys->GetRandomPointInNavigableRadius(SpawnLocation, Radius, RandomPoint))
	{
		MoveToLocation(RandomPoint.Location, 50.f);
	}
	else
	{
		// No navmesh point found — retry after the wait time
		GetWorldTimerManager().SetTimer(
			WanderWaitTimer, this, &AUNSEnemyAIController::PickNextWanderPoint,
			WaitTime, false
		);
	}
}

void AUNSEnemyAIController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	Super::OnMoveCompleted(RequestID, Result);

	if (!EnemyPawn) return;

	if (CurrentState == EEnemyAIState::Wander)
	{
		const float WaitTime = EnemyPawn->EnemyData ? EnemyPawn->EnemyData->WanderWaitTime : 2.f;
		GetWorldTimerManager().SetTimer(
			WanderWaitTimer, this, &AUNSEnemyAIController::PickNextWanderPoint,
			WaitTime, false
		);
	}
	else if (CurrentState == EEnemyAIState::Reposition)
	{
		TransitionTo(IsValid(EnemyPawn->CurrentTarget) ? EEnemyAIState::Chase : EEnemyAIState::Wander);
	}
}

// ─── Chase ────────────────────────────────────────────────────────────────────

void AUNSEnemyAIController::TickChase()
{
	if (!IsValid(EnemyPawn))
	{
		return;
	}
	
	AActor* Target = EnemyPawn->CurrentTarget;
	if (!IsValid(Target))
	{
		TransitionTo(EEnemyAIState::Wander);
		return;
	}

	const UUNSEnemyData* Data = EnemyPawn->EnemyData;
	const float PrimaryRange = Data ? Data->PrimaryAttackRange : 200.f;
	const float SecondaryRange = Data ? Data->SecondaryAttackRange : 450.f;
	const bool bHasSecondary = Data && Data->bHasSecondaryAbility;

	if (const float Distance = FVector::Dist2D(EnemyPawn->GetActorLocation(), Target->GetActorLocation());
		Distance <= PrimaryRange)
	{
		StartAttack(true);
	}
	else if (bHasSecondary && Distance <= SecondaryRange)
	{
		StartAttack(false);
	}
	else
	{
		// Small acceptance radius so the enemy always closes to melee range
		// before TickChase re-checks the attack distance threshold
		MoveToActor(Target, PrimaryRange * 0.5f);
	}
}

// ─── Attack ───────────────────────────────────────────────────────────────────

void AUNSEnemyAIController::StartAttack(const bool bPrimary)
{
	if (!IsValid(EnemyPawn))
	{
		return;
	}
	
	TransitionTo(EEnemyAIState::Attacking);

	// Face target before the ability plays its montage
	if (IsValid(EnemyPawn->CurrentTarget))
	{
		if (const FVector Dir = (EnemyPawn->CurrentTarget->GetActorLocation() - EnemyPawn->GetActorLocation()).GetSafeNormal2D();
			!Dir.IsNearlyZero())
		{
			EnemyPawn->SetActorRotation(Dir.Rotation());
		}
	}

	if (const FGameplayAbilitySpecHandle Handle = bPrimary ? EnemyPawn->PrimaryAbilityHandle : EnemyPawn->SecondaryAbilityHandle;
		!EnemyPawn->GetAbilitySystemComponent()->TryActivateAbility(Handle))
	{
		// Ability on cooldown or blocked — resume chasing until it's available
		TransitionTo(EEnemyAIState::Chase);
	}
}

void AUNSEnemyAIController::OnAbilityEnded(const FAbilityEndedData& EndedData)
{
	if (CurrentState != EEnemyAIState::Attacking || !IsValid(EnemyPawn))
	{
		return;
	}
	
	// Only react to our own enemy abilities ending, not player GAS effects
	if (EndedData.AbilitySpecHandle != EnemyPawn->PrimaryAbilityHandle &&
		EndedData.AbilitySpecHandle != EnemyPawn->SecondaryAbilityHandle)
	{
		return;
	}

	// If cancelled (e.g. by Die()), NotifyDeath already handled the transition
	if (EndedData.bWasCancelled)
	{
		return;
	}
	
	const UUNSEnemyData* Data = EnemyPawn->EnemyData;
	const float WaitTime = Data ? Data->PostAttackWaitTime : 0.f;

	if (WaitTime > 0.f)
	{
		// Stay stopped in Attacking state during the wait — StopMovement was already called
		GetWorldTimerManager().SetTimer(PostAttackTimer, [this]()
		{
			if (!IsValid(EnemyPawn))
			{
				return;
			}
			ResumeAfterAttack();
		}, WaitTime, false);
	}
	else
	{
		ResumeAfterAttack();
	}
}

void AUNSEnemyAIController::ResumeAfterAttack()
{
	if (!IsValid(EnemyPawn->CurrentTarget))
	{
		TransitionTo(EEnemyAIState::Wander);
		return;
	}

	const UUNSEnemyData* Data = EnemyPawn->EnemyData;

	if (const float RepositionDist = Data ? Data->RepositionMinDistance : 0.f;
		RepositionDist > 0.f)
	{
		if (const float Distance = FVector::Dist2D(EnemyPawn->GetActorLocation(), EnemyPawn->CurrentTarget->GetActorLocation());
			Distance < RepositionDist)
		{
			TransitionTo(EEnemyAIState::Reposition);
			return;
		}
	}

	TransitionTo(EEnemyAIState::Chase);
}

// ─── Reposition ───────────────────────────────────────────────────────────────

void AUNSEnemyAIController::RepositionFromTarget()
{
	if (!IsValid(EnemyPawn) || !IsValid(EnemyPawn->CurrentTarget))
	{
		return;
	}
	
	const UUNSEnemyData* Data = EnemyPawn->EnemyData;
	const float Dist = Data ? Data->RepositionMinDistance : 200.f;

	const FVector EnemyLoc  = EnemyPawn->GetActorLocation();
	const FVector TargetLoc = EnemyPawn->CurrentTarget->GetActorLocation();

	FVector AwayDir = (EnemyLoc - TargetLoc).GetSafeNormal2D();
	if (AwayDir.IsNearlyZero())
	{
		// Directly on top of target — pick a random cardinal direction
		const float Angle = FMath::FRandRange(0.f, 2.f * PI);
		AwayDir = FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.f);
	}

	// Aim slightly past the threshold so the poll timer doesn't immediately re-trigger
	const FVector DesiredLoc = TargetLoc + AwayDir * (Dist * 1.1f);

	UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!IsValid(NavSys))
	{
		TransitionTo(EEnemyAIState::Chase);
		return;
	}

	if (FNavLocation NavPoint;
		NavSys->ProjectPointToNavigation(DesiredLoc, NavPoint))
	{
		MoveToLocation(NavPoint.Location, 50.f);
	}
	else if (NavSys->GetRandomPointInNavigableRadius(DesiredLoc, 200.f, NavPoint))
	{
		MoveToLocation(NavPoint.Location, 50.f);
	}
	else
	{
		// No nav point reachable — skip repositioning
		TransitionTo(EEnemyAIState::Chase);
	}
}

void AUNSEnemyAIController::TickReposition()
{
	if (!EnemyPawn) return;

	if (!IsValid(EnemyPawn->CurrentTarget))
	{
		TransitionTo(EEnemyAIState::Wander);
		return;
	}

	const UUNSEnemyData* Data = EnemyPawn->EnemyData;
	const float RepositionDist = Data ? Data->RepositionMinDistance : 0.f;

	const float Distance = FVector::Dist2D(EnemyPawn->GetActorLocation(), EnemyPawn->CurrentTarget->GetActorLocation());
	if (Distance >= RepositionDist)
	{
		TransitionTo(EEnemyAIState::Chase);
	}
}

// ─── Perception ───────────────────────────────────────────────────────────────

void AUNSEnemyAIController::OnTargetDetected(AActor* Actor, FAIStimulus Stimulus)
{
	if (!IsValid(EnemyPawn))
	{
		return;
	}
	
	// Only aggro onto player-controlled pawns
	if (const APawn* DetectedPawn = Cast<APawn>(Actor);
		!IsValid(DetectedPawn) || !DetectedPawn->IsPlayerControlled())
	{
		return;
	}
	
	if (Stimulus.WasSuccessfullySensed())
	{
		EnemyPawn->CurrentTarget = Actor;
		SetFocus(Actor);

		if (CurrentState == EEnemyAIState::Wander)
		{
			TransitionTo(EEnemyAIState::Chase);
		}
	}
	else
	{
		EnemyPawn->CurrentTarget = nullptr;
		ClearFocus(EAIFocusPriority::Gameplay);

		// Only interrupt chase — let an active attack finish naturally
		if (CurrentState == EEnemyAIState::Chase)
		{
			TransitionTo(EEnemyAIState::Wander);
		}
	}
}
