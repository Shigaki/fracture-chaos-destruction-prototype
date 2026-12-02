// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "UNSSessionSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FUNSSessionResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString HostName;

	UPROPERTY(BlueprintReadOnly)
	int32 CurrentPlayers = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 MaxPlayers = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 PingInMs = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUNSOnCreateSessionComplete, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUNSOnFindSessionsComplete, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUNSOnJoinSessionComplete, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUNSOnDestroySessionComplete, bool, bWasSuccessful);

/**
 * Wraps IOnlineSessionPtr (Steam) so hosting/joining a lobby is a C++-owned,
 * Blueprint-callable flow instead of raw OnlineSubsystem nodes in BP_CreateSession/BP_JoinSession.
 */
UCLASS()
class UNSTABLE_API UUNSSessionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	public:
		// Best-effort cleanup so stopping PIE / closing a Standalone build doesn't leave a
		// stale session registered for next time. Not guaranteed to complete (the GameInstance
		// is tearing down), which is why CreateSession also defends against a stale session.
		virtual void Deinitialize() override;

		UFUNCTION(BlueprintCallable, Category = "Session")
		void CreateSession(int32 MaxPlayers = 2, bool bIsPrivate = false);

		UFUNCTION(BlueprintCallable, Category = "Session")
		void FindSessions(int32 MaxResults = 50);

		UFUNCTION(BlueprintCallable, Category = "Session")
		void JoinSessionByIndex(int32 Index);

		UFUNCTION(BlueprintCallable, Category = "Session")
		void DestroySession();

		UFUNCTION(BlueprintCallable, Category = "Session")
		TArray<FUNSSessionResult> GetSearchResults() const;

			// Host-only. Travels everyone from the lobby into the match. No-ops (with a
			// warning) if called on a client -- only the listen-server host has authority.
			UFUNCTION(BlueprintCallable, Category = "Session")
			void StartMatch();

		UPROPERTY(BlueprintAssignable, Category = "Session")
		FUNSOnCreateSessionComplete OnCreateSessionComplete;

		UPROPERTY(BlueprintAssignable, Category = "Session")
		FUNSOnFindSessionsComplete OnFindSessionsComplete;

		UPROPERTY(BlueprintAssignable, Category = "Session")
		FUNSOnJoinSessionComplete OnJoinSessionComplete;

		UPROPERTY(BlueprintAssignable, Category = "Session")
		FUNSOnDestroySessionComplete OnDestroySessionComplete;

		/** Lobby map the host travels to (as a listen server) once session creation succeeds. */
		UPROPERTY(EditDefaultsOnly, Category = "Session")
		FString LobbyMapName = TEXT("/Game/Unstable/Levels/L_Lobby");

		/** Match map StartMatch travels everyone to once the host starts the match from the lobby. */
		UPROPERTY(EditDefaultsOnly, Category = "Session")
		FString DestinationMapName = TEXT("/Game/Unstable/Levels/L_World_01_Test");

	private:
		// Actual session-creation logic, called directly when no stale session is registered,
		// or after CreateSession clears one out.
		void CreateSessionInternal(int32 MaxPlayers, bool bIsPrivate);

		void HandleCreateSessionComplete(FName InSessionName, bool bWasSuccessful);
		void HandleFindSessionsComplete(bool bWasSuccessful);
		void HandleJoinSessionComplete(FName InSessionName, EOnJoinSessionCompleteResult::Type Result);
		void HandleDestroySessionComplete(FName InSessionName, bool bWasSuccessful);

		// Fires when CreateSession has to clear out a stale session (e.g. left over from a
		// PIE session that stopped without DestroySession running) before it can retry.
		// Deliberately separate from HandleDestroySessionComplete/OnDestroySessionComplete so
		// this internal cleanup never shows up as a user-facing "session destroyed" event.
		void HandleStaleSessionDestroyed(FName InSessionName, bool bWasSuccessful);

		IOnlineSessionPtr GetSessionInterface() const;

		static const FName SessionName;

		TSharedPtr<FOnlineSessionSearch> SessionSearch;

		FDelegateHandle CreateSessionCompleteDelegateHandle;
		FDelegateHandle FindSessionsCompleteDelegateHandle;
		FDelegateHandle JoinSessionCompleteDelegateHandle;
		FDelegateHandle DestroySessionCompleteDelegateHandle;
		FDelegateHandle StaleSessionDestroyDelegateHandle;

		int32 PendingCreateMaxPlayers = 2;
		bool bPendingCreateIsPrivate = false;

		// OnlineSubsystemSteam silently ignores a FindSessions call while one is already
		// in-flight (logs "Ignoring game search request while one is pending" and never fires
		// the completion delegate for it) -- without this guard, a second call (e.g. the
		// Refresh button pressed while the panel's auto-refresh-on-activate search is still
		// pending) would still overwrite SessionSearch/FindSessionsCompleteDelegateHandle here,
		// causing the real search's eventual results to be read from the wrong (empty,
		// never-actually-searched) object and leaking the real call's delegate handle.
		bool bFindSessionsInProgress = false;
};
