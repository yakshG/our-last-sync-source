#include "MainGameMode.h"
#include "CoreGameInstance.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

void AMainGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	FString CheatResult = UGameplayStatics::ParseOption(Options, TEXT("CheatMatch"));
	if (CheatResult == "True")
	{
		HasCheatMatch = true;
		UE_LOG(LogTemp, Warning, TEXT("[MainGameMode] InitGame: HasCheatMatch is set to true."));
	}
	
	Super::InitGame(MapName, Options, ErrorMessage);
}

void AMainGameMode::BeginPlay()
{
	Super::BeginPlay();

	UCoreGameInstance* CoreGI = GetGameInstance<UCoreGameInstance>();
	if (CoreGI)
	{
		UGameViewportClient* ViewportClient = CoreGI->GetGameViewportClient();
		if (ViewportClient)
		{
			ViewportClient->SetForceDisableSplitscreen(false);
			UE_LOG(LogTemp, Warning, TEXT("[MainGameMode] BeginPlay: enabling split screen."));
		}
	}

	if (HasCheatMatch)
	{
		FTimerHandle CreatePlayer;
		GetWorldTimerManager().SetTimer(CreatePlayer, this, &AMainGameMode::CreateSecondPlayer, 0.2f, false);
	}
}

void AMainGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);

	if (APlayerController* ExitingPC = Cast<APlayerController>(Exiting))
	{
		UE_LOG(LogTemp, Warning, TEXT("[MainGameMode] A player has disconnected."));

		UCoreGameInstance* CoreGI = GetGameInstance<UCoreGameInstance>();
		if (CoreGI)
		{
			CoreGI->ReturnToMainMenu();
		}
	}
}

UClass* AMainGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	if (InController && InController->PlayerState)
	{
		UCoreGameInstance* CoreGI = GetGameInstance<UCoreGameInstance>();
		if (!CoreGI) return Super::GetDefaultPawnClassForController(InController);

		FString PlayerKey = TEXT("Player1");

		APlayerController* PC = Cast<APlayerController>(InController);
		if (PC)
		{
			if (PC->GetLocalPlayer() && PC->GetLocalPlayer()->GetControllerId() > 0)
				PlayerKey = TEXT("Player2");
			else if (!PC->IsLocalController())
				PlayerKey = TEXT("Player2");
		}

		UE_LOG(LogTemp, Warning, TEXT("[MainGameMode] Checking selection for slot: %s"), *PlayerKey);

		if (HasCheatMatch)
		{
			UE_LOG(LogTemp, Warning, TEXT("[MainGameMode] spawning robots from pre-defined TMap."));

			if (PlayerKey == "Player1")
			{
				return RobotClasses[0];
			}
			else
			{
				return RobotClasses[2];
			}
		}

		if (CoreGI && CoreGI->PlayerCharacterSelections.Contains(PlayerKey))
		{
			int32 ChosenIndex = CoreGI->PlayerCharacterSelections[PlayerKey];

			if (RobotClasses.Contains(ChosenIndex) && RobotClasses[ChosenIndex] != nullptr)
			{
				UE_LOG(LogTemp, Warning, TEXT("[MainGameMode] Spawning specific robot for %s"), *PlayerKey);
				return RobotClasses[ChosenIndex];
			}
		}
	}
	
	UE_LOG(LogTemp, Warning, TEXT("[MainGameMode] No pawn class found."));
	return Super::GetDefaultPawnClassForController(InController);
}

AActor* AMainGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	if (!Player) return Super::ChoosePlayerStart_Implementation(Player);

	FName TargetTag = FName("Player1");

	APlayerController* PC = Cast<APlayerController>(Player);
	if (PC)
	{
		if (PC->GetLocalPlayer() && PC->GetLocalPlayer()->GetControllerId() > 0)
			TargetTag = FName("Player2");
		else if (!PC->IsLocalController())
			TargetTag = FName("Player2");
		else if (!PC->GetLocalPlayer())
		{
			APlayerController* Player1PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
			if (Player1PC && Player1PC != PC)
				TargetTag = FName("Player2");
		}
	}

	TArray<AActor*> FoundPlayerStarts;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), FoundPlayerStarts);

	for (AActor* Actor : FoundPlayerStarts)
	{
		APlayerStart* PStart = Cast<APlayerStart>(Actor);
		if (PStart && PStart->PlayerStartTag == TargetTag)
		{
			UE_LOG(LogTemp, Warning, TEXT("[MainGameMode] ChoosePlayerStart: Routing controller to playerstart tag: %s"), *TargetTag.ToString())
			return PStart;
		}
	}

	UE_LOG(LogTemp, Error, TEXT("[MainGameMode] Could not find PlayerStart with tag: %s! Using engine default."), *TargetTag.ToString());
	return Super::ChoosePlayerStart_Implementation(Player);
}

void AMainGameMode::CreateSecondPlayer()
{
	FString OutError;
	ULocalPlayer* NewLocalPlayer = GetGameInstance()->CreateLocalPlayer(1, OutError, false);
	if (NewLocalPlayer)
	{
		NewLocalPlayer->SetControllerId(1);
		NewLocalPlayer->SpawnPlayActor(TEXT(""), OutError, GetWorld());
	}
}