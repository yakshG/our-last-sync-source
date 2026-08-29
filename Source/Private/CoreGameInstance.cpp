#include "CoreGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "MultiplayerSubsystem.h"
#include "Engine/Engine.h"

UCoreGameInstance::UCoreGameInstance()
{
}

void UCoreGameInstance::Init()
{
	Super::Init();

	if (GEngine)
	{
		GEngine->OnNetworkFailure().AddUObject(this, &UCoreGameInstance::HandleNetworkFailure);
	}
}

void UCoreGameInstance::HandleNetworkFailure(UWorld* World, UNetDriver* NetDriver, ENetworkFailure::Type FailureType, const FString& ErrorString)
{
	UE_LOG(LogTemp, Warning, TEXT("[CoreGameInstance] Network Failure: %s. Returning to Main Menu."), *ErrorString);

	ReturnToMainMenu();
}

void UCoreGameInstance::SetMultiplayerMode(EMultiplayerMode NewMode)
{
	UE_LOG(LogTemp, Error, TEXT("[CoreGameInstance] SetMultipayerMode: setting new mode: %d"), static_cast<int32>(NewMode));
	MultiplayerMode = NewMode;
}

void UCoreGameInstance::SetLocalGame(const FString& MapName)
{
	MultiplayerMode = EMultiplayerMode::Local;
	UGameplayStatics::OpenLevel(GetWorld(), FName(*MapName), true, TEXT("listen"));
}

void UCoreGameInstance::SetOnlineGame(const FString& MapName)
{
	MultiplayerMode = EMultiplayerMode::Online;

	UMultiplayerSubsystem* MSS = GetSubsystem<UMultiplayerSubsystem>();
	if (!MSS)
	{
		UE_LOG(LogTemp, Error, TEXT("[CoreGameInstance] SetOnlineGame: MultiplayerSubsystem not found!"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("[CoreGameInstance] SetOnlineGame: setting online game mode"));

	MSS->LevelName = MapName;
	MSS->CreateSessionInternal();

}

void UCoreGameInstance::ReturnToMainMenu()
{
	UE_LOG(LogTemp, Warning, TEXT("[CoreGameInstance] ReturnToMainMenu: Cleaning up local players..."));


	TArray<ULocalPlayer*> ExistingPlayers = GetLocalPlayers();

	for (int32 i = ExistingPlayers.Num() - 1; i > 0; i--)
	{
		if (ULocalPlayer* PlayerToRemove = ExistingPlayers[i])
		{
			RemoveLocalPlayer(PlayerToRemove);
			UE_LOG(LogTemp, Warning, TEXT("[CoreGameInstance] ReturnToMainMenu: Removed local player %d"), i);
		}
	}

	if (MultiplayerMode == EMultiplayerMode::Online)
	{
		if (UMultiplayerSubsystem* MSS = GetSubsystem<UMultiplayerSubsystem>())
			MSS->DestroySessionInternal();
	}

	MultiplayerMode = EMultiplayerMode::Local;

	Super::ReturnToMainMenu();
}
