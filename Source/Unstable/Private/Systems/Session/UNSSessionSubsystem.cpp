// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/Session/UNSSessionSubsystem.h"
#include "OnlineSubsystem.h"
#include "OnlineSessionSettings.h"
#include "Online/OnlineSessionNames.h"
#include "Engine/World.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"

const FName UUNSSessionSubsystem::SessionName = FName(TEXT("UnstableSession"));

namespace
{
	// AppID 480 (Spacewar) is a shared public test AppID used by countless unrelated Steamworks
	// dev projects. Without a distinguishing key, FindSessions' lobby search returns every public
	// lobby on that AppID, not just ours. Every session we create is tagged with this key/value,
	// and every search filters on it, so we only ever see -- and can only ever be found by -- our
	// own game's sessions.
	const FName GameTagKey(TEXT("UNS_GAME_TAG"));
	const FString GameTagValue(TEXT("Unstable"));
}

void UUNSSessionSubsystem::Deinitialize()
{
	const IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (SessionInterface.IsValid() && SessionInterface->GetNamedSession(SessionName) != nullptr)
	{
		SessionInterface->DestroySession(SessionName);
	}

	Super::Deinitialize();
}

IOnlineSessionPtr UUNSSessionSubsystem::GetSessionInterface() const
{
	const IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (!OnlineSubsystem)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] No online subsystem present"), *FString(__FUNCTION__));
		return nullptr;
	}

	return OnlineSubsystem->GetSessionInterface();
}

void UUNSSessionSubsystem::CreateSession(int32 MaxPlayers, bool bIsPrivate)
{
	const IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (!SessionInterface.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Session interface is not valid"), *FString(__FUNCTION__));
		OnCreateSessionComplete.Broadcast(false);
		return;
	}

	if (SessionInterface->GetNamedSession(SessionName) != nullptr)
	{
		// A session from a previous run (e.g. PIE stopped without DestroySession running) is
		// still registered locally -- clear it out first, then retry CreateSession.
		UE_LOG(LogTemp, Warning, TEXT("[%s] Stale session '%s' already exists, destroying it before retrying"), *FString(__FUNCTION__), *SessionName.ToString());

		PendingCreateMaxPlayers = MaxPlayers;
		bPendingCreateIsPrivate = bIsPrivate;

		StaleSessionDestroyDelegateHandle = SessionInterface->AddOnDestroySessionCompleteDelegate_Handle(
			FOnDestroySessionCompleteDelegate::CreateUObject(this, &UUNSSessionSubsystem::HandleStaleSessionDestroyed));

		if (!SessionInterface->DestroySession(SessionName))
		{
			SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(StaleSessionDestroyDelegateHandle);
			UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to destroy stale session"), *FString(__FUNCTION__));
			OnCreateSessionComplete.Broadcast(false);
		}
		return;
	}

	CreateSessionInternal(MaxPlayers, bIsPrivate);
}

void UUNSSessionSubsystem::HandleStaleSessionDestroyed(FName InSessionName, bool bWasSuccessful)
{
	if (const IOnlineSessionPtr SessionInterface = GetSessionInterface(); SessionInterface.IsValid())
		SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(StaleSessionDestroyDelegateHandle);

	if (!bWasSuccessful)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to destroy stale session"), *FString(__FUNCTION__));
		OnCreateSessionComplete.Broadcast(false);
		return;
	}

	CreateSessionInternal(PendingCreateMaxPlayers, bPendingCreateIsPrivate);
}

void UUNSSessionSubsystem::CreateSessionInternal(int32 MaxPlayers, bool bIsPrivate)
{
	const IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (!SessionInterface.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Session interface is not valid"), *FString(__FUNCTION__));
		OnCreateSessionComplete.Broadcast(false);
		return;
	}

	const ULocalPlayer* LocalPlayer = GetGameInstance()->GetFirstGamePlayer();
	if (!IsValid(LocalPlayer))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] LocalPlayer is not valid"), *FString(__FUNCTION__));
		OnCreateSessionComplete.Broadcast(false);
		return;
	}

	FOnlineSessionSettings SessionSettings;
	SessionSettings.bIsLANMatch = false;
	SessionSettings.NumPublicConnections = MaxPlayers;
	SessionSettings.bShouldAdvertise = !bIsPrivate;
	SessionSettings.bUsesPresence = true;
	SessionSettings.bAllowJoinInProgress = true;
	SessionSettings.bAllowJoinViaPresence = true;
	SessionSettings.bUseLobbiesIfAvailable = true;
	SessionSettings.Set(GameTagKey, GameTagValue, EOnlineDataAdvertisementType::ViaOnlineService);

	CreateSessionCompleteDelegateHandle = SessionInterface->AddOnCreateSessionCompleteDelegate_Handle(
		FOnCreateSessionCompleteDelegate::CreateUObject(this, &UUNSSessionSubsystem::HandleCreateSessionComplete));

	if (!SessionInterface->CreateSession(*LocalPlayer->GetPreferredUniqueNetId(), SessionName, SessionSettings))
	{
		SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateSessionCompleteDelegateHandle);
		UE_LOG(LogTemp, Warning, TEXT("[%s] CreateSession call failed"), *FString(__FUNCTION__));
		OnCreateSessionComplete.Broadcast(false);
	}
}

void UUNSSessionSubsystem::HandleCreateSessionComplete(FName InSessionName, bool bWasSuccessful)
{
	if (const IOnlineSessionPtr SessionInterface = GetSessionInterface(); SessionInterface.IsValid())
		SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateSessionCompleteDelegateHandle);

	if (bWasSuccessful)
	{
		if (UWorld* World = GetGameInstance()->GetWorld(); IsValid(World))
			World->ServerTravel(LobbyMapName + TEXT("?listen"));
	}

	OnCreateSessionComplete.Broadcast(bWasSuccessful);
}

void UUNSSessionSubsystem::FindSessions(int32 MaxResults)
{
	if (bFindSessionsInProgress)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] A search is already in progress -- ignoring (Steam would silently swallow this call anyway)"), *FString(__FUNCTION__));
		return;
	}

	const IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (!SessionInterface.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Session interface is not valid"), *FString(__FUNCTION__));
		OnFindSessionsComplete.Broadcast(false);
		return;
	}

	const ULocalPlayer* LocalPlayer = GetGameInstance()->GetFirstGamePlayer();
	if (!IsValid(LocalPlayer))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] LocalPlayer is not valid"), *FString(__FUNCTION__));
		OnFindSessionsComplete.Broadcast(false);
		return;
	}

	SessionSearch = MakeShared<FOnlineSessionSearch>();
	SessionSearch->MaxSearchResults = MaxResults;
	SessionSearch->bIsLanQuery = false;

	// CreateSession hosts via a Steam Lobby (bUseLobbiesIfAvailable/bUsesPresence), so the
	// search must also target lobbies -- without this, OnlineSubsystemSteam::FindSessions
	// falls back to the legacy internet dedicated-server-list ping flow instead, which never
	// sees lobby-hosted sessions at all (see FOnlineSessionSteam::FindInternetSession).
	SessionSearch->QuerySettings.Set(SEARCH_LOBBIES, true, EOnlineComparisonOp::Equals);
	SessionSearch->QuerySettings.Set(GameTagKey, GameTagValue, EOnlineComparisonOp::Equals);

	FindSessionsCompleteDelegateHandle = SessionInterface->AddOnFindSessionsCompleteDelegate_Handle(
		FOnFindSessionsCompleteDelegate::CreateUObject(this, &UUNSSessionSubsystem::HandleFindSessionsComplete));

	bFindSessionsInProgress = true;

	if (!SessionInterface->FindSessions(*LocalPlayer->GetPreferredUniqueNetId(), SessionSearch.ToSharedRef()))
	{
		bFindSessionsInProgress = false;
		SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindSessionsCompleteDelegateHandle);
		UE_LOG(LogTemp, Warning, TEXT("[%s] FindSessions call failed"), *FString(__FUNCTION__));
		OnFindSessionsComplete.Broadcast(false);
	}
}

void UUNSSessionSubsystem::HandleFindSessionsComplete(bool bWasSuccessful)
{
	bFindSessionsInProgress = false;

	if (const IOnlineSessionPtr SessionInterface = GetSessionInterface(); SessionInterface.IsValid())
		SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindSessionsCompleteDelegateHandle);

	OnFindSessionsComplete.Broadcast(bWasSuccessful);
}

TArray<FUNSSessionResult> UUNSSessionSubsystem::GetSearchResults() const
{
	TArray<FUNSSessionResult> Results;
	if (!SessionSearch.IsValid())
		return Results;

	for (const FOnlineSessionSearchResult& SearchResult : SessionSearch->SearchResults)
	{
		FUNSSessionResult Result;
		Result.HostName = SearchResult.Session.OwningUserName;
		Result.MaxPlayers = SearchResult.Session.SessionSettings.NumPublicConnections;
		Result.CurrentPlayers = Result.MaxPlayers - SearchResult.Session.NumOpenPublicConnections;
		Result.PingInMs = SearchResult.PingInMs;
		Results.Add(Result);
	}

	return Results;
}

void UUNSSessionSubsystem::StartMatch()
{
	UWorld* World = GetGameInstance() ? GetGameInstance()->GetWorld() : nullptr;
	if (!IsValid(World) || !IsValid(World->GetAuthGameMode()))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Only the host can start the match"), *FString(__FUNCTION__));
		return;
	}

	World->ServerTravel(DestinationMapName + TEXT("?listen"));
}

void UUNSSessionSubsystem::JoinSessionByIndex(int32 Index)
{
	const IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (!SessionInterface.IsValid() || !SessionSearch.IsValid() || !SessionSearch->SearchResults.IsValidIndex(Index))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] No valid session search result at index %d"), *FString(__FUNCTION__), Index);
		OnJoinSessionComplete.Broadcast(false);
		return;
	}

	const ULocalPlayer* LocalPlayer = GetGameInstance()->GetFirstGamePlayer();
	if (!IsValid(LocalPlayer))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] LocalPlayer is not valid"), *FString(__FUNCTION__));
		OnJoinSessionComplete.Broadcast(false);
		return;
	}

	JoinSessionCompleteDelegateHandle = SessionInterface->AddOnJoinSessionCompleteDelegate_Handle(
		FOnJoinSessionCompleteDelegate::CreateUObject(this, &UUNSSessionSubsystem::HandleJoinSessionComplete));

	if (!SessionInterface->JoinSession(*LocalPlayer->GetPreferredUniqueNetId(), SessionName, SessionSearch->SearchResults[Index]))
	{
		SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionCompleteDelegateHandle);
		UE_LOG(LogTemp, Warning, TEXT("[%s] JoinSession call failed"), *FString(__FUNCTION__));
		OnJoinSessionComplete.Broadcast(false);
	}
}

void UUNSSessionSubsystem::HandleJoinSessionComplete(FName InSessionName, EOnJoinSessionCompleteResult::Type Result)
{
	const IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (SessionInterface.IsValid())
		SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionCompleteDelegateHandle);

	const bool bWasSuccessful = Result == EOnJoinSessionCompleteResult::Success;
	if (bWasSuccessful && SessionInterface.IsValid())
	{
		FString ConnectString;
		if (SessionInterface->GetResolvedConnectString(InSessionName, ConnectString))
		{
			if (APlayerController* PlayerController = GetGameInstance()->GetFirstLocalPlayerController(); IsValid(PlayerController))
				PlayerController->ClientTravel(ConnectString, TRAVEL_Absolute);
		}
	}

	OnJoinSessionComplete.Broadcast(bWasSuccessful);
}

void UUNSSessionSubsystem::DestroySession()
{
	const IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (!SessionInterface.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Session interface is not valid"), *FString(__FUNCTION__));
		OnDestroySessionComplete.Broadcast(false);
		return;
	}

	DestroySessionCompleteDelegateHandle = SessionInterface->AddOnDestroySessionCompleteDelegate_Handle(
		FOnDestroySessionCompleteDelegate::CreateUObject(this, &UUNSSessionSubsystem::HandleDestroySessionComplete));

	if (!SessionInterface->DestroySession(SessionName))
	{
		SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(DestroySessionCompleteDelegateHandle);
		UE_LOG(LogTemp, Warning, TEXT("[%s] DestroySession call failed"), *FString(__FUNCTION__));
		OnDestroySessionComplete.Broadcast(false);
	}
}

void UUNSSessionSubsystem::HandleDestroySessionComplete(FName InSessionName, bool bWasSuccessful)
{
	if (const IOnlineSessionPtr SessionInterface = GetSessionInterface(); SessionInterface.IsValid())
		SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(DestroySessionCompleteDelegateHandle);

	OnDestroySessionComplete.Broadcast(bWasSuccessful);
}
