#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "LobbyGameState.generated.h"

UENUM(BlueprintType)
enum class EMultiplayerMode : uint8
{
	Local,
	Online
};

UENUM(BlueprintType)
enum class ELobbyPhase : uint8
{
	Lobby,
	CharacterSelection
};

USTRUCT(BlueprintType)
struct FLobbySlotData
{
	GENERATED_BODY();

	UPROPERTY(BlueprintReadOnly)
	FString PlayerName;

	UPROPERTY(BlueprintReadOnly)
	bool bIsOccupied = false;
};

DECLARE_MULTICAST_DELEGATE(FOnMultiplayerModeReady);
DECLARE_MULTICAST_DELEGATE(FOnPlayerArrayChanged);
DECLARE_MULTICAST_DELEGATE(FOnLobbyStateUpdated);
DECLARE_MULTICAST_DELEGATE(FOnCharacterSelectionStarted);
DECLARE_MULTICAST_DELEGATE(FOnReturnedToLobby);

UCLASS()
class SINGULARITY_API ALobbyGameState : public AGameStateBase
{
	GENERATED_BODY()
	
private:
	UPROPERTY(ReplicatedUsing = OnRep_MultiplayerMode)
	EMultiplayerMode CurrentMode = EMultiplayerMode::Local;

public:
	ALobbyGameState();

	UPROPERTY(ReplicatedUsing = OnRep_LobbySlots)
	TArray<FLobbySlotData> LobbySlots;

	UPROPERTY(ReplicatedUsing = OnRep_LobbyPhase)
	ELobbyPhase CurrentLobbyPhase = ELobbyPhase::Lobby;

	FOnMultiplayerModeReady OnMultiplayerModeReady;
	FOnPlayerArrayChanged OnPlayerArrayChanged;
	FOnLobbyStateUpdated OnLobbyStateUpdated;
	FOnCharacterSelectionStarted OnCharacterSelectionStarted;
	FOnReturnedToLobby OnReturnedToLobby;

	EMultiplayerMode GetMultiplayerMode() const { return CurrentMode; }

	void SetMultiplayerMode(EMultiplayerMode NewMode);

	void UpdateLobbySlots(int32 SlotIndex, const FString& InPlayerName, bool bOccupied);
	void StartCharacterSelection();
	void ResetAllPlayerSelectionStates();
	void ReturnToLobby();

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void AddPlayerState(APlayerState* PlayerState) override;
	virtual void RemovePlayerState(APlayerState* PlayerState) override;

	UFUNCTION()
	void OnRep_MultiplayerMode();

	UFUNCTION()
	void OnRep_LobbySlots();

	UFUNCTION()
	void OnRep_LobbyPhase();

};
