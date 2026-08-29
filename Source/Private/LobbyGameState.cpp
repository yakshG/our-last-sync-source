#include "LobbyGameState.h"
#include "LobbyPlayerState.h"
#include "Net/UnrealNetwork.h"

ALobbyGameState::ALobbyGameState()
{
	bReplicates = true;

	LobbySlots.SetNum(2);
}

void ALobbyGameState::SetMultiplayerMode(EMultiplayerMode NewMode)
{
	if (!HasAuthority())
		return;

	CurrentMode = NewMode;

	UE_LOG(LogTemp, Warning, TEXT("[LobbyGameState] SetMultipayerMode: setting new mode: %d"), static_cast<int32>(NewMode));
	
	OnMultiplayerModeReady.Broadcast();
}

void ALobbyGameState::UpdateLobbySlots(int32 SlotIndex, const FString& InPlayerName, bool bOccupied)
{
	if (HasAuthority() && LobbySlots.IsValidIndex(SlotIndex))
	{
		LobbySlots[SlotIndex].PlayerName = InPlayerName;
		LobbySlots[SlotIndex].bIsOccupied = bOccupied;

		OnLobbyStateUpdated.Broadcast();
	}
}

void ALobbyGameState::StartCharacterSelection()
{
	if (HasAuthority())
	{
		ResetAllPlayerSelectionStates();
		CurrentLobbyPhase = ELobbyPhase::CharacterSelection;
		OnRep_LobbyPhase();
	}
}

void ALobbyGameState::ResetAllPlayerSelectionStates()
{
	if (!HasAuthority()) return;

	UE_LOG(LogTemp, Warning, TEXT("[LobbyGameState] ResetAllPlayerSelectionStates: wiping character selection data for all players."));

	for (APlayerState* PS : PlayerArray)
	{
		if (ALobbyPlayerState* SPS = Cast<ALobbyPlayerState>(PS))
		{
			SPS->HoveredRobotIndex = 0;
			SPS->bConfirmed = false;
			SPS->LockedIndex = -1;

			if (GetNetMode() == NM_ListenServer)
			{
				SPS->ForceCharacterSelectionUpdate();
			}
		}
	}
}

void ALobbyGameState::ReturnToLobby()
{
	if (HasAuthority())
	{
		CurrentLobbyPhase = ELobbyPhase::Lobby;

		OnRep_LobbyPhase();
	}
}

void ALobbyGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ALobbyGameState, CurrentMode);
	DOREPLIFETIME(ALobbyGameState, LobbySlots);
	DOREPLIFETIME(ALobbyGameState, CurrentLobbyPhase);
}

void ALobbyGameState::AddPlayerState(APlayerState* PlayerState)
{
	Super::AddPlayerState(PlayerState);

	OnPlayerArrayChanged.Broadcast();
}

void ALobbyGameState::RemovePlayerState(APlayerState* PlayerState)
{
	Super::RemovePlayerState(PlayerState);

	OnPlayerArrayChanged.Broadcast();
}

void ALobbyGameState::OnRep_LobbySlots()
{
	UE_LOG(LogTemp, Warning, TEXT("[LobbyGameState] Client received new Lobby Slot data."));
	OnLobbyStateUpdated.Broadcast();
}

void ALobbyGameState::OnRep_LobbyPhase()
{
	if (CurrentLobbyPhase == ELobbyPhase::CharacterSelection)
	{
		UE_LOG(LogTemp, Warning, TEXT("[LobbyGameState] Client starting character selection."));
		OnCharacterSelectionStarted.Broadcast();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[LobbyGameState] Client returning to lobby."));
		OnReturnedToLobby.Broadcast();
	}
}

void ALobbyGameState::OnRep_MultiplayerMode()
{
	UE_LOG(LogTemp, Warning, TEXT("[LobbyGameState] OnRep_MultiplayerMode: mode replicated to client as %d"), static_cast<int32>(CurrentMode));
	OnMultiplayerModeReady.Broadcast();
}