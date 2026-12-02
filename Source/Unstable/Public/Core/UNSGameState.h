// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "UNSGameState.generated.h"

UENUM(BlueprintType)
enum class EUNSMatchState : uint8
{
	WaitingToStart,
	InProgress,
	Won,
	Lost
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMatchStateChanged, EUNSMatchState, NewState);

UCLASS()
class UNSTABLE_API AUNSGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	// Broadcast on every client (and the server) whenever MatchState changes.
	// Bind HUD/round-end UI to this instead of polling GetMatchState().
	UPROPERTY(BlueprintAssignable, Category = "Match")
	FOnMatchStateChanged OnMatchStateChanged;

	// Authority-only — call from AUNSGameMode to progress the match.
	void SetMatchState(EUNSMatchState NewState);

	UFUNCTION(BlueprintPure, Category = "Match")
	EUNSMatchState GetMatchState() const { return MatchState; }

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
	UPROPERTY(ReplicatedUsing = OnRep_MatchState)
	EUNSMatchState MatchState = EUNSMatchState::WaitingToStart;

	UFUNCTION()
	void OnRep_MatchState();
};
