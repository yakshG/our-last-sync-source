#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "GameUIManager.h"
#include "RobotPlayerController.generated.h"

class UCommonActivatableWidget;
class UInputAction;
class UInputMappingContext;

UCLASS()
class SINGULARITY_API ARobotPlayerController : public APlayerController
{
	GENERATED_BODY()

private:
	UGameUIManager* UIManager;

	UFUNCTION(Server, Reliable)
	void Server_SetPauseState();

protected:
	UPROPERTY()
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem;

	virtual void BeginPlay() override;
	virtual void ReceivedPlayer() override;
	virtual void SetupInputComponent() override;
	virtual void AcknowledgePossession(APawn* MyPawn) override;

public:
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UGameUIManager> GameUIManagerClass;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* PauseAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* Global_IMC;

	void SetPauseState();
	void SetInputGameMode();
	
};
