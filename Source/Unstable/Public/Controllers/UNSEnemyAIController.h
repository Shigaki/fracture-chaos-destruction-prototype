// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "UNSEnemyAIController.generated.h"

class UAISenseConfig_Sight;
class AUNSEnemyCharacter;
struct FAIStimulus;
struct FAbilityEndedData;

UENUM(BlueprintType)
enum class EEnemyAIState : uint8
{
	Wander      UMETA(DisplayName="Wander"),
	Chase       UMETA(DisplayName="Chase"),
	Attacking   UMETA(DisplayName="Attacking"),
	Reposition  UMETA(DisplayName="Reposition"),
	Dead        UMETA(DisplayName="Dead")
};

UCLASS()
class UNSTABLE_API AUNSEnemyAIController : public AAIController
{
	GENERATED_BODY()

public:
	AUNSEnemyAIController();

	// Called by AUNSEnemyCharacter::Die() so the controller clears its timers immediately
	void NotifyDeath();

	UFUNCTION(BlueprintPure, Category="AI")
	EEnemyAIState GetCurrentState() const { return CurrentState; }

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	virtual void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) override;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAIPerceptionComponent> Perception;

	UPROPERTY()
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UFUNCTION()
	void OnTargetDetected(AActor* Actor, FAIStimulus Stimulus);

private:
	void TransitionTo(const EEnemyAIState NewState);

	void PickNextWanderPoint();
	void TickChase();
	void StartAttack(const bool bPrimary);
	void RepositionFromTarget();
	void TickReposition();
	void ResumeAfterAttack();

	void OnAbilityEnded(const FAbilityEndedData& EndedData);

	EEnemyAIState CurrentState = EEnemyAIState::Wander;

	UPROPERTY()
	TObjectPtr<AUNSEnemyCharacter> EnemyPawn;

	FVector SpawnLocation = FVector::ZeroVector;

	FTimerHandle ChaseTickTimer;
	FTimerHandle WanderWaitTimer;
	FTimerHandle RepositionPollTimer;
	FTimerHandle PostAttackTimer;
};
