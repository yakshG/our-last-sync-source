#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "LobbyGameState.h"
#include "CoreGameInstance.generated.h"

UCLASS()
class SINGULARITY_API UCoreGameInstance : public UGameInstance
{
	GENERATED_BODY()

private:
	EMultiplayerMode MultiplayerMode = EMultiplayerMode::Local;

	void HandleNetworkFailure(UWorld* World, UNetDriver* NetDriver, ENetworkFailure::Type FailureType, const FString& ErrorString);

public:
	UCoreGameInstance();
	virtual void Init() override;

	UFUNCTION(BlueprintCallable)
	EMultiplayerMode GetMultiplayerMode() const { return MultiplayerMode; }

	void SetMultiplayerMode(EMultiplayerMode NewMode);

	// called in UI
	UFUNCTION(BlueprintCallable, Category = "Mode")
	void SetLocalGame(const FString& MapName);

	// called in UI
	UFUNCTION(BlueprintCallable, Category = "Mode")
	void SetOnlineGame(const FString& MapName);

	UFUNCTION(BlueprintCallable, Category = "Session")
	virtual void ReturnToMainMenu() override;

	UPROPERTY(BlueprintReadWrite, Category = "Game Data")
	TMap<FString, int32> PlayerCharacterSelections;
};
