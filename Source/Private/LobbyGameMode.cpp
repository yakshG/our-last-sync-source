#include "LobbyGameMode.h"
#include "CoreGameInstance.h"
#include "LobbyGameState.h"
#include "LobbyPlayerState.h"

ALobbyGameMode::ALobbyGameMode()
{
	bUseSeamlessTravel = true;
}

void ALobbyGameMode::BeginPlay()
{
	Super::BeginPlay();

	UCoreGameInstance* CoreGI = GetGameInstance<UCoreGameInstance>();
	if (!CoreGI) return;

	ALobbyGameState* LobbyGameState = GetGameState<ALobbyGameState>();
	if (!LobbyGameState) return;

	EMultiplayerMode Mode = CoreGI->GetMultiplayerMode();

	// set the multiplayer mode in game state for replication
	LobbyGameState->SetMultiplayerMode(Mode);

	UE_LOG(LogTemp, Warning, TEXT("[LobbyGameMode] BeginPlay: new mode set: %d"), static_cast<int32>(Mode));

	FTimerHandle CreatePlayer;
	GetWorldTimerManager().SetTimer(CreatePlayer, this, &ALobbyGameMode::CreateSecondPlayer, 0.2f, false);

}

void ALobbyGameMode::PostLogin(APlayerController* NewPlayer)
{
	UE_LOG(LogTemp, Warning, TEXT("[LobbyGameMode] PostLogin : %s."), *NewPlayer->GetName());

	Super::PostLogin(NewPlayer);

	ALobbyGameState* LobbyGS = GetGameState<ALobbyGameState>();
	if (!LobbyGS || !NewPlayer || !NewPlayer->PlayerState) return;

	if (LobbyGS->CurrentLobbyPhase == ELobbyPhase::Lobby)
	{
		FString IncomingName = NewPlayer->PlayerState->GetPlayerName();

		if (!LobbyGS->LobbySlots[0].bIsOccupied)
		{
			UE_LOG(LogTemp, Warning, TEXT("[LobbyGameMode] updating slot 0."));
			LobbyGS->UpdateLobbySlots(0, IncomingName, true);
		}
		else if (!LobbyGS->LobbySlots[1].bIsOccupied)
		{
			UE_LOG(LogTemp, Warning, TEXT("[LobbyGameMode] updating slot 1."));
			LobbyGS->UpdateLobbySlots(1, IncomingName, true);
		}
		else
			UE_LOG(LogTemp, Warning, TEXT("[LobbyGameMode] lobby full."));
	}
}

void ALobbyGameMode::Logout(AController* Exiting)
{
	ALobbyGameState* LobbyGameState = GetGameState<ALobbyGameState>();
	bool bWasInCharacterSelection = false;

	if (LobbyGameState && Exiting && !Exiting->IsLocalController())
	{
		UE_LOG(LogTemp, Warning, TEXT("[LobbyGameMode] Client disconected. Clearing Slot 1."));
		LobbyGameState->UpdateLobbySlots(1, TEXT(""), false);

		if (LobbyGameState->CurrentLobbyPhase == ELobbyPhase::CharacterSelection)
		{
			LobbyGameState->ReturnToLobby();
		}
	}

	Super::Logout(Exiting);
}

void ALobbyGameMode::CreateSecondPlayer()
{
	UCoreGameInstance* CoreGI = GetGameInstance<UCoreGameInstance>();
	if (!CoreGI) return;

	if (CoreGI->GetMultiplayerMode() == EMultiplayerMode::Local)
	{
		// creates second local player
		FString OutError;
		ULocalPlayer* NewLocalPlayer = GetGameInstance()->CreateLocalPlayer(1, OutError, true);
		if (NewLocalPlayer)
		{
			NewLocalPlayer->SetControllerId(1);
			UE_LOG(LogTemp, Warning, TEXT("[LobbyGameMode] BeginPlay: second local player created."));

			UGameViewportClient* ViewportClient = CoreGI->GetGameViewportClient();
			if (ViewportClient)
			{
				ViewportClient->SetForceDisableSplitscreen(true);
				UE_LOG(LogTemp, Warning, TEXT("[LobbyGameMode] BeginPlay: disabling split screen."));
			}
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("[LobbyGameMode] BeginPlay: failed to create second local player: %s"), *OutError);
		}
	}
}

void ALobbyGameMode::StartGame()
{
	UCoreGameInstance* CoreGI = GetGameInstance<UCoreGameInstance>();
	ALobbyGameState* LobbyGS = GetGameState<ALobbyGameState>();

	if (!CoreGI || !LobbyGS) return;

	CoreGI->PlayerCharacterSelections.Empty();

	for (APlayerState* PS : LobbyGS->PlayerArray)
	{
		if (ALobbyPlayerState* LobbyPS = Cast<ALobbyPlayerState>(PS))
		{
			FString PlayerKey = TEXT("Player1");

			if (APlayerController* PC = Cast<APlayerController>(LobbyPS->GetOwner()))
			{
				if (PC->GetLocalPlayer() && PC->GetLocalPlayer()->GetControllerId() > 0)
					PlayerKey = TEXT("Player2");
				else if (!PC->IsLocalController())
					PlayerKey = TEXT("Player2");
			}


			CoreGI->PlayerCharacterSelections.Add(PlayerKey, LobbyPS->LockedIndex);

			UE_LOG(LogTemp, Warning, TEXT("[LobbyGameMode] Saved %s's choice: Index %d"), *PlayerKey, LobbyPS->LockedIndex);
		}
	}

	GetWorld()->ServerTravel(TEXT("/Game/Maps/Hub1?listen"));
}