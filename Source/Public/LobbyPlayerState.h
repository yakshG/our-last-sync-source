#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "LobbyPlayerState.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnCharacterStateChanged);

UCLASS()
class SINGULARITY_API ALobbyPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	UPROPERTY(ReplicatedUsing = OnRep_CharacterState)
	int32 HoveredRobotIndex = 1;

	UPROPERTY(ReplicatedUsing = OnRep_CharacterState)
	int32 LockedIndex = -1;

	UPROPERTY(ReplicatedUsing = OnRep_CharacterState)
	bool bConfirmed = false;

	// delegate for UI to update
	FOnCharacterStateChanged OnCharacterStateChanged;

	void ForceCharacterSelectionUpdate() { OnRep_CharacterState(); }

protected:
	ALobbyPlayerState();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_CharacterState();
};
