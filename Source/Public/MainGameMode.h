#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BaseRobot.h"
#include "MainGameMode.generated.h"

UCLASS()
class SINGULARITY_API AMainGameMode : public AGameModeBase
{
	GENERATED_BODY()

private:
	bool HasCheatMatch = false;

	void CreateSecondPlayer();

protected:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Player")
	TMap<int32, TSubclassOf<ABaseRobot>> RobotClasses;

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void BeginPlay() override;
	virtual void Logout(AController* Exiting) override;

public:
	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

};
