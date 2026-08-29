#include "CharSelectWidget.h"
#include "CommonButtonBase.h"
#include "PlayerTokenWidget.h"
#include "LobbyGameState.h"
#include "LobbyPlayerController.h"
#include "LobbyPlayerState.h"
#include "LobbyGameMode.h"
#include "CoreGameInstance.h"

void UCharSelectWidget::NativeOnActivated()
{
	Super::NativeOnActivated();

	UE_LOG(LogTemp, Warning, TEXT("[CharSelectWidget] NativeOnActivated: Initializing Character selection UI."));

	HideWidget(StartButton);

	if (StartButton) StartButton->OnClicked().AddUObject(this, &UCharSelectWidget::OnClickedStart);
	if (BackButton) BackButton->OnClicked().AddUObject(this, &UCharSelectWidget::OnClickedBack);

	ALobbyGameState* LobbyGS = GetWorld()->GetGameState<ALobbyGameState>();
	if (LobbyGS)
	{
		LobbyGS->CurrentLobbyPhase = ELobbyPhase::CharacterSelection;

		LobbyGS->OnReturnedToLobby.AddUObject(this, &UCharSelectWidget::HandleReturnToLobby);

		LobbyGS->OnPlayerArrayChanged.AddUObject(this, &UCharSelectWidget::HandlePlayerArrayChanged);
	}

	HandlePlayerArrayChanged();
}

void UCharSelectWidget::NativeOnDeactivated()
{
	if (ALobbyGameState* LobbyGameState = GetWorld()->GetGameState<ALobbyGameState>())
	{
		LobbyGameState->OnReturnedToLobby.RemoveAll(this);
		LobbyGameState->OnPlayerArrayChanged.RemoveAll(this);

		for (APlayerState* PS : LobbyGameState->PlayerArray)
		{
			if (ALobbyPlayerState* SPS = Cast<ALobbyPlayerState>(PS))
			{
				SPS->OnCharacterStateChanged.RemoveAll(this);
			}
		}
	}

	if (StartButton) StartButton->OnClicked().RemoveAll(this);
	if (BackButton) BackButton->OnClicked().RemoveAll(this);

	Super::NativeOnDeactivated();
}

void UCharSelectWidget::OnClickedStart()
{
	ALobbyGameMode* GM = GetWorld()->GetAuthGameMode<ALobbyGameMode>();
	if (GM)
		GM->StartGame();
}

void UCharSelectWidget::OnClickedBack()
{
	ALobbyGameState* LobbyGS = GetWorld()->GetGameState<ALobbyGameState>();
	ALobbyPlayerController* PC = Cast<ALobbyPlayerController>(GetOwningPlayer());
	UCoreGameInstance* CoreGI = GetGameInstance<UCoreGameInstance>();

	if (!LobbyGS || !PC || !CoreGI) return;

	if (CoreGI->GetMultiplayerMode() == EMultiplayerMode::Local)
	{
		UE_LOG(LogTemp, Warning, TEXT("[CharSelectWidget] Local game canceled. Returning to Main Menu."));
		CoreGI->ReturnToMainMenu();
		return;
	}

	if (PC->HasAuthority())
	{
		UE_LOG(LogTemp, Warning, TEXT("[CharSelectWidget] Online Host went back. Returning to Lobby Phase."));
		LobbyGS->ReturnToLobby();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[CharSelectWidget] Online Client disconnected. Returing to Main Menu."));
		CoreGI->ReturnToMainMenu();
	}
}

void UCharSelectWidget::HandleReturnToLobby()
{
	UE_LOG(LogTemp, Warning, TEXT("[CharSelWidget] Host went back. Tearing down UI."));

	DeactivateWidget();
}

void UCharSelectWidget::HandlePlayerArrayChanged()
{
	ALobbyGameState* LobbyGS = GetWorld()->GetGameState<ALobbyGameState>();
	if (!LobbyGS) return;

	for (APlayerState* PS : LobbyGS->PlayerArray)
	{
		if (ALobbyPlayerState* LobbyPS = Cast<ALobbyPlayerState>(PS))
		{
			LobbyPS->OnCharacterStateChanged.RemoveAll(this);

			LobbyPS->OnCharacterStateChanged.AddUObject(this, &UCharSelectWidget::UpdateSelectionWidgets);
		}
	}

	UpdateSelectionWidgets();
}

void UCharSelectWidget::UpdateSelectionWidgets()
{
	ALobbyGameState* LobbyGameState = GetWorld()->GetGameState<ALobbyGameState>();
	if (!LobbyGameState) return;

	TArray<APlayerState*> SortedPlayers = LobbyGameState->PlayerArray;
	SortedPlayers.Sort([](const APlayerState& A, const APlayerState& B) { return A.GetPlayerId() < B.GetPlayerId();	});

	ALobbyPlayerState* P1State = SortedPlayers.IsValidIndex(0) ? Cast<ALobbyPlayerState>(LobbyGameState->PlayerArray[0]) : nullptr;
	ALobbyPlayerState* P2State = SortedPlayers.IsValidIndex(1) ? Cast<ALobbyPlayerState>(LobbyGameState->PlayerArray[1]) : nullptr;

	if (Player1_Token) Player1_Token->UpdateFromPlayerState(P1State);
	if (Player2_Token) Player2_Token->UpdateFromPlayerState(P2State);

	ALobbyPlayerController* PC = Cast<ALobbyPlayerController>(GetOwningPlayer());
	if (PC && PC->HasAuthority())
	{
		if (P1State && P1State->bConfirmed && P2State && P2State->bConfirmed)
			ShowWidget(StartButton);
		else
			HideWidget(StartButton);
		return;
	}

	HideWidget(StartButton);
}

void UCharSelectWidget::ShowWidget(UWidget* WidgetToShow)
{
	if (WidgetToShow)
		WidgetToShow->SetVisibility(ESlateVisibility::Visible);
}

void UCharSelectWidget::HideWidget(UWidget* WidgetToHide)
{
	if (WidgetToHide)
		WidgetToHide->SetVisibility(ESlateVisibility::Collapsed);
}

UPlayerTokenWidget* UCharSelectWidget::GetLocalPlayerToken()
{
	ALobbyPlayerState* LocalPS = GetOwningPlayerState<ALobbyPlayerState>();
	if (!LocalPS) return nullptr;

	if (Player1_Token && Player1_Token->GetBoundPlayerState() == LocalPS) return Player1_Token;
	if (Player2_Token && Player2_Token->GetBoundPlayerState() == LocalPS) return Player2_Token;
	return nullptr;
}
