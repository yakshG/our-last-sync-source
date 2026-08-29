#include "MainGameState.h"
#include "Net/UnrealNetwork.h"

void AMainGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMainGameState, InitPlayerState);
	DOREPLIFETIME(AMainGameState, bDialogueActive);
	DOREPLIFETIME(AMainGameState, ActiveDialogue);
}

void AMainGameState::OnRep_DialogueState()
{
	OnDialogueStateChanged.Broadcast();
}

void AMainGameState::OnRep_PauseState()
{
	UE_LOG(LogTemp, Warning, TEXT("[MainGameState] Game Pause State Changed broadcast."));
	OnGamePauseStateChanged.Broadcast();
}

void AMainGameState::Multicast_SetPauseState_Implementation(APlayerState* InitiatorPS)
{
	InitPlayerState = InitiatorPS;
	OnRep_PauseState();
}

void AMainGameState::SetActiveDialogue(FDialogueStruct Dialogue)
{
	if (!HasAuthority())
		return;

	ActiveDialogue = Dialogue;
	bDialogueActive = true;

	OnDialogueStateChanged.Broadcast();
}

void AMainGameState::ClearDialogue()
{
	if (!HasAuthority())
		return;

	bDialogueActive = false;

	OnDialogueStateChanged.Broadcast();
}

void AMainGameState::AddStoredActor(AActor* Actor)
{
	if (!HasAuthority() || !Actor)
		return;

	StoredActors.Add(Actor);

	// destroy old entries if array exceeds 10
	const int32 MaxStoredActors = 10;
	while (StoredActors.Num() > MaxStoredActors)
	{
		AActor* Oldest = StoredActors[0];
		StoredActors.RemoveAt(0);

		if (IsValid(Oldest))
			Oldest->Destroy();

		UE_LOG(LogTemp, Warning, TEXT("[LobbyGameState] AddStoredActor: cap exceeded, destroyed oldest. Remaining: %d"), StoredActors.Num());
	}
	UE_LOG(LogTemp, Warning, TEXT("[LobbyGameState] AddStoredActor: stored %s. Total: %d"), *Actor->GetName(), StoredActors.Num());
}

bool AMainGameState::SpawnConsumedActor(AActor*& OutActor)
{
	if (!HasAuthority() || StoredActors.IsEmpty())
		return false;

	OutActor = StoredActors[0];
	StoredActors.RemoveAt(0);

	UE_LOG(LogTemp, Warning, TEXT("[LobbyGameState] ConsumeOneActor: consumed %s. Remaining: %d"), *OutActor->GetName(), StoredActors.Num());
	return true;
}

bool AMainGameState::HasStoredActors() const
{
	return !StoredActors.IsEmpty();
}