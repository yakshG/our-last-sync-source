#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "DialogueStruct.h"
#include "MainGameState.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnDialogueStateChanged);
DECLARE_MULTICAST_DELEGATE(FOnGamePauseStateChanged);

UCLASS()
class SINGULARITY_API AMainGameState : public AGameStateBase
{
	GENERATED_BODY()
	
private:
	UPROPERTY(ReplicatedUsing = OnRep_DialogueState)
	bool bDialogueActive = false;

	UPROPERTY(ReplicatedUsing = OnRep_DialogueState)
	FDialogueStruct ActiveDialogue;

public:
	UPROPERTY(ReplicatedUsing = OnRep_PauseState)
	APlayerState* InitPlayerState;

	// server-only array; populated by BlackHole, consumed by WhiteHole
	// no replication needed as both systems run authority-only
	TArray<AActor*> StoredActors;

	// dialogue system called by WorldSubsystem
	void SetActiveDialogue(FDialogueStruct Dialogue);
	void ClearDialogue();

	bool IsDialogueActive() const { return bDialogueActive; }
	const FDialogueStruct& GetActiveDialogue() const { return ActiveDialogue; }

	void AddStoredActor(AActor* Actor);  // should be called by black hole only
	bool SpawnConsumedActor(AActor*& OutActor);
	bool HasStoredActors() const;

	FOnGamePauseStateChanged OnGamePauseStateChanged;

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_SetPauseState(APlayerState* InitiatorPS);

	FOnDialogueStateChanged OnDialogueStateChanged;

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_DialogueState();

	UFUNCTION()
	void OnRep_PauseState();

};
