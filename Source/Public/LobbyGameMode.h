#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "LobbyGameMode.generated.h"

UCLASS()
class SINGULARITY_API ALobbyGameMode : public AGameModeBase
{
	GENERATED_BODY()

private:
	void CreateSecondPlayer();

public:
	ALobbyGameMode();
	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;

	void StartGame();

};
