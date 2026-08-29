#include "RobotPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "MainGameState.h"
#include "MainGameMode.h"
#include "EnhancedInputComponent.h"
#include "CommonActivatableWidget.h"
#include "GameFramework/PlayerState.h"

void ARobotPlayerController::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("[RobotPlayerController] Beginplay on %s"), *GetName());

	SetInputGameMode();
}

void ARobotPlayerController::ReceivedPlayer()
{
	Super::ReceivedPlayer();

	if (IsLocalController())
	{
		UE_LOG(LogTemp, Warning, TEXT("[RobotPlayerController] %s is a local controller."), *GetName());
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			UE_LOG(LogTemp, Warning, TEXT("[RobotPlayerController] Adding Global IMC to player: %s"), *GetName());
			Subsystem->AddMappingContext(Global_IMC, 10);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("[RobotPlayerController] Cannot add Global IMC to player: %s"), *GetName());
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[RobotPlayerController] %s is not a local controller."), *GetName());
	}
}

void ARobotPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Started, this, &ARobotPlayerController::SetPauseState);
	}
}

void ARobotPlayerController::SetInputGameMode()
{
	FInputModeGameOnly InputMode;
	SetInputMode(InputMode);
	SetShowMouseCursor(false);
}

void ARobotPlayerController::AcknowledgePossession(APawn* MyPawn)
{
	Super::AcknowledgePossession(MyPawn);

	if (!IsLocalController()) return;

	if (GameUIManagerClass)
	{
		UIManager = CreateWidget<UGameUIManager>(this, GameUIManagerClass);
		if (UIManager)
		{
			UIManager->AddToPlayerScreen();
			UE_LOG(LogTemp, Warning, TEXT("[RobotPlayerController] Adding UI Manager to player screen."));
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("[RobotPlayerController] Acknowledging possession."))
}

void ARobotPlayerController::SetPauseState()
{
	UE_LOG(LogTemp, Warning, TEXT("[RobotPlayerController] Setting pause state."))
	Server_SetPauseState();
}

void ARobotPlayerController::Server_SetPauseState_Implementation()
{
	AMainGameMode* MainGM = Cast<AMainGameMode>(GetWorld()->GetAuthGameMode());
	AMainGameState* MainGS = Cast<AMainGameState>(GetWorld()->GetGameState());
	if (!MainGM && !MainGS) return;

	if (MainGM->IsPaused())
	{
		UE_LOG(LogTemp, Warning, TEXT("[RobotPlayerController] Server_RPC Setting pause state to false	"));
		MainGM->ClearPause();
		MainGS->Multicast_SetPauseState(nullptr);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[RobotPlayerController] Server_RPC Setting pause state to true"));
		MainGS->Multicast_SetPauseState(GetPlayerState<APlayerState>());
		MainGM->SetPause(this);
	}
}