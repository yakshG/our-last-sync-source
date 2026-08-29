#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "OnlineSessionSettings.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "MultiplayerSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSessionDestroyDelegate);

UCLASS()
class SINGULARITY_API UMultiplayerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	FString LevelName = "";

	UPROPERTY(BlueprintReadOnly)
	bool bSteamClientFound = false;

protected:
	bool bPendingCreateAfterDestroy = false;
	bool bPendingJoinAfterDestroy = false;
	FOnlineSessionSearchResult CachedInviteResult;

	IOnlineSessionPtr SessionInterface;
	TSharedPtr<FOnlineSessionSearch> SessionSearch;

	FDelegateHandle CreateSessionCompleteHandle;
	FDelegateHandle DestroySessionCompleteHandle;
	FDelegateHandle JoinSessionCompleteHandle;
	FDelegateHandle InviteAcceptedHandle;

public:
	UMultiplayerSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	
	UPROPERTY(BlueprintReadOnly)
	bool bIsLAN = false;

	bool bSessionCreated = false;

	UPROPERTY(BlueprintAssignable)
	FSessionDestroyDelegate SessionDestroyDel;

	UFUNCTION(BlueprintCallable)
	void CreateSessionInternal();

	UFUNCTION(BlueprintCallable)
	void DestroySessionInternal();

	UFUNCTION(BlueprintCallable)
	void ShowInviteUI();

	UFUNCTION(BlueprintCallable)
	void OpenLobbyLevel();

protected:
	
	void OnSessionCreated(FName SessionName, bool WasSuccessful);
	void OnSessionDestroyed(FName SessionName, bool WasSuccessful);
	void OnSessionInviteAccepted(bool WasSuccessful, int32 ControllerID, FUniqueNetIdPtr UserID, const FOnlineSessionSearchResult& InviteResult);
	void OnSessionJoined(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
	
};
