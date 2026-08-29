#include "LobbyPlayerState.h"
#include "Net/UnrealNetwork.h"

ALobbyPlayerState::ALobbyPlayerState()
{
	HoveredRobotIndex = 1;
}

void ALobbyPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ALobbyPlayerState, HoveredRobotIndex);
	DOREPLIFETIME(ALobbyPlayerState, LockedIndex);
	DOREPLIFETIME(ALobbyPlayerState, bConfirmed);
}

void ALobbyPlayerState::OnRep_CharacterState()
{
	OnCharacterStateChanged.Broadcast();
}
