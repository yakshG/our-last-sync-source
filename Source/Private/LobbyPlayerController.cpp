#include "LobbyPlayerController.h"
#include "LobbyGameState.h"
#include "LobbyPlayerState.h"
#include "CoreGameInstance.h"
#include "Net/UnrealNetwork.h"
#include "Math/UnrealMathUtility.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

void ALobbyPlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void ALobbyPlayerController::ReceivedPlayer()
{
	Super::ReceivedPlayer();
	
	UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] ReceivedPlayer called."));

	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (LobbyMappingContext)
			{
				Subsystem->AddMappingContext(LobbyMappingContext, 0);
				UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] LobbyMappingContext added."));
				UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] PC Name: %s | ControllerID: %d"), *GetName(), GetLocalPlayer()->GetControllerId());
			}
		}
	}

	if (IsLocalController() && GetWorld()->GetMapName().Contains("Lobby"))
	{
		CreateLobbyWidget();
	}
}

void ALobbyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] binding input actions."));

		if (IA_Left) EnhancedInputComponent->BindAction(IA_Left, ETriggerEvent::Started, this, &ALobbyPlayerController::OnInputLeft);
		if (IA_Right) EnhancedInputComponent->BindAction(IA_Right, ETriggerEvent::Started, this, &ALobbyPlayerController::OnInputRight);
		if (IA_Thumstick_X) EnhancedInputComponent->BindAction(IA_Thumstick_X, ETriggerEvent::Triggered, this, &ALobbyPlayerController::OnInputThumstickX);
		if (IA_ToggleSel) EnhancedInputComponent->BindAction(IA_ToggleSel, ETriggerEvent::Started, this, &ALobbyPlayerController::OnInputSelect);
	}
}

void ALobbyPlayerController::OnInputLeft()
{
	UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] Input left."));
	Server_MoveCharSelection(-1);
}

void ALobbyPlayerController::OnInputRight()
{
	UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] Input right."));
	Server_MoveCharSelection(1);
}

void ALobbyPlayerController::OnInputSelect()
{
	UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] Input select."));
	Server_ToggleSelection();
}

void ALobbyPlayerController::OnInputThumstickX(const FInputActionValue& Value)
{
	float AxisValue = Value.Get<float>();

	if (FMath::Abs(AxisValue) > 0.6f)
	{
		if (bCanMoveSelection)
		{
			UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] can move selection"));
			Server_MoveCharSelection(AxisValue > 0 ? 1 : -1);
			bCanMoveSelection = false;
		}
	}
	else if (FMath::Abs(AxisValue) < 0.2f)
	{
		UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] cannot move selection"));
		bCanMoveSelection = true;
	}
}

void ALobbyPlayerController::CreateLobbyWidget()
{
	// creates widget for lobby level
	if (!IsLocalController())
		return;

	UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] CreateLobbyWidget: creating lobby widget."));

	LobbyWidget = CreateWidget<UCommonUserWidget>(this, LobbyWidgetClass);
	if (LobbyWidget)
	{
		UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController]: Adding lobby widget to playerscreen."));
		LobbyWidget->AddToPlayerScreen();
	}
	else
		UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController]: widget creation failed."));
}

void ALobbyPlayerController::Server_MoveCharSelection_Implementation(int32 Direction)
{
	ALobbyPlayerState* MyPlayerState = GetPlayerState<ALobbyPlayerState>();
	if (!MyPlayerState || MyPlayerState->bConfirmed) return;

	int TargetIndex = MyPlayerState->HoveredRobotIndex + Direction;
	if (TargetIndex < 0 || TargetIndex > 2) return;
	
	MyPlayerState->HoveredRobotIndex = TargetIndex;
	UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] Server_MoveCharSelection: new hovered index: %d"), MyPlayerState->HoveredRobotIndex);

	if (GetNetMode() == NM_ListenServer)
	{
		MyPlayerState->ForceCharacterSelectionUpdate();
		UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] Server_MoveCharSelection: forcing char selection update for server."));
	}
}

void ALobbyPlayerController::Server_ToggleSelection_Implementation()
{
	ALobbyPlayerState* MyPlayerState = GetPlayerState<ALobbyPlayerState>();
	if (!MyPlayerState) return;
	
	// can't lock index 0
	if (MyPlayerState->HoveredRobotIndex == 1) return;

	// unlock selection
	if (MyPlayerState->bConfirmed)
	{
		MyPlayerState->bConfirmed = false;
		MyPlayerState->LockedIndex = -1;

		if (GetNetMode() == NM_ListenServer)
		{
			MyPlayerState->ForceCharacterSelectionUpdate();
		}

		return;
	}
	
	ALobbyGameState* LobbyGameState = GetWorld()->GetGameState<ALobbyGameState>();
	if (LobbyGameState)
	{
		for (APlayerState* OtherPS : LobbyGameState->PlayerArray)
		{
			if (OtherPS == MyPlayerState) continue;

			if (ALobbyPlayerState* OtherSPS = Cast<ALobbyPlayerState>(OtherPS))
			{
				if (OtherSPS->bConfirmed && OtherSPS->LockedIndex == MyPlayerState->HoveredRobotIndex)
				{
					UE_LOG(LogTemp, Warning, TEXT("[LobbyPlayerController] Server_Toggle_Lock: selection rejected! slot already taken."));
					return;
				}
			}
		}
	}

	// lock selection
	MyPlayerState->bConfirmed = true;
	MyPlayerState->LockedIndex = MyPlayerState->HoveredRobotIndex;

	if (GetNetMode() == NM_ListenServer)
	{
		MyPlayerState->ForceCharacterSelectionUpdate();
	}
}