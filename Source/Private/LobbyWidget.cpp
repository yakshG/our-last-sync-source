#include "LobbyWidget.h"
#include "CommonButtonBase.h"
#include "CommonTextBlock.h"
#include "LobbyGameState.h"
#include "Components/Image.h"
#include "LobbyPlayerController.h"
#include "MultiplayerSubsystem.h"
#include "CoreGameInstance.h"
#include "TimerManager.h"
#include "CharSelectWidget.h"

void ULobbyWidget::NativeOnActivated()
{
	Super::NativeOnActivated();

	UE_LOG(LogTemp, Warning, TEXT("[LobbyWidget] NativeOnActivated: Initializing Lobby UI."));

	if (ProceedButton) ProceedButton->SetVisibility(ESlateVisibility::Collapsed);
	if (InviteButton) InviteButton->SetVisibility(ESlateVisibility::Collapsed);

	if (ProceedButton) ProceedButton->OnClicked().AddUObject(this, &ULobbyWidget::OnClickedProceed);
	if (DisconnectButton) DisconnectButton->OnClicked().AddUObject(this, &ULobbyWidget::OnClickedDisconnect);
	if (InviteButton) InviteButton->OnClicked().AddUObject(this, &ULobbyWidget::OnClickedInvite);

	BindGameStateDelegates();
}

void ULobbyWidget::BindGameStateDelegates()
{
	ALobbyGameState* LobbyGameState = GetWorld()->GetGameState<ALobbyGameState>();
	if (LobbyGameState)
	{
		UE_LOG(LogTemp, Warning, TEXT("[LobbyWidget] NativeOnActivated: Binding to GameState's lobby slot delegate"));
		LobbyGameState->OnLobbyStateUpdated.AddUObject(this, &ULobbyWidget::UpdateWidgetUI);
		LobbyGameState->OnCharacterSelectionStarted.AddUObject(this, &ULobbyWidget::HandleCharacterSelection);

		UpdateWidgetUI();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[LobbyWidget] BindGameStateDelegates: GameState not ready. Polling again..."));
		GetWorld()->GetTimerManager().SetTimer(GameStatePollTimer, this, &ULobbyWidget::BindGameStateDelegates, 0.1f, false);
	}
}

void ULobbyWidget::NativeOnDeactivated()
{
	if (GetWorld())
		GetWorld()->GetTimerManager().ClearTimer(GameStatePollTimer);

	if (ALobbyGameState* LobbyGameState = GetWorld()->GetGameState<ALobbyGameState>())
	{
		LobbyGameState->OnLobbyStateUpdated.RemoveAll(this);
		LobbyGameState->OnCharacterSelectionStarted.RemoveAll(this);
	}

	if (ProceedButton) ProceedButton->OnClicked().RemoveAll(this);
	if (DisconnectButton) DisconnectButton->OnClicked().RemoveAll(this);
	if (InviteButton) InviteButton->OnClicked().RemoveAll(this);

	Super::NativeOnDeactivated();
}

void ULobbyWidget::OnClickedProceed()
{
	if (ALobbyGameState* LobbyGameState = GetWorld()->GetGameState<ALobbyGameState>())
		LobbyGameState->StartCharacterSelection();
}

void ULobbyWidget::OnClickedDisconnect()
{
	UE_LOG(LogTemp, Warning, TEXT("[ULobbyWidget] Disconnecting.."));

	UCoreGameInstance* CoreGI = GetGameInstance<UCoreGameInstance>();
	if (CoreGI)
	{
		CoreGI->ReturnToMainMenu();
	}
}

void ULobbyWidget::OnClickedInvite()
{
	UGameInstance* GameInstance = GetGameInstance();

	if (GameInstance)
	{
		if (UMultiplayerSubsystem* MSS = GameInstance->GetSubsystem<UMultiplayerSubsystem>())
		{
			MSS->ShowInviteUI();
		}
	}
}

void ULobbyWidget::UpdateWidgetUI()
{
	ALobbyGameState* LobbyGameState = GetWorld()->GetGameState<ALobbyGameState>();

	if (!LobbyGameState) return;

	// Player 1 - Server (Host)
	if (LobbyGameState->LobbySlots.IsValidIndex(0) && LobbyGameState->LobbySlots[0].bIsOccupied)
	{
		if (Player1_Image) Player1_Image->SetVisibility(ESlateVisibility::Visible);
		if (Player1_Text) Player1_Text->SetText(FText::FromString(LobbyGameState->LobbySlots[0].PlayerName));
	}
	else
	{
		if (Player1_Image) Player1_Image->SetVisibility(ESlateVisibility::Collapsed);
		if (Player1_Text) Player1_Text->SetText(FText::GetEmpty());
	}

	// Player 2 - Client
	if (LobbyGameState->LobbySlots.IsValidIndex(1) && LobbyGameState->LobbySlots[1].bIsOccupied)
	{
		if (Player2_Image) Player2_Image->SetVisibility(ESlateVisibility::Visible);
		if (Player2_Text) Player2_Text->SetText(FText::FromString(LobbyGameState->LobbySlots[1].PlayerName));
	}
	else
	{
		if (Player2_Image) Player2_Image->SetVisibility(ESlateVisibility::Collapsed);
		if (Player2_Text) Player2_Text->SetText(FText::GetEmpty());
	}

	// Proceed Button
	ALobbyPlayerController* PC = Cast<ALobbyPlayerController>(GetOwningPlayer());
	bool bSlot0Ready = LobbyGameState->LobbySlots.IsValidIndex(0) && LobbyGameState->LobbySlots[0].bIsOccupied;
	bool bSlot1Ready = LobbyGameState->LobbySlots.IsValidIndex(1) && LobbyGameState->LobbySlots[1].bIsOccupied;
	if (ProceedButton)
	{
		if (PC && PC->HasAuthority())
		{
			ProceedButton->SetVisibility((bSlot0Ready && bSlot1Ready) ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
		}
		else
		{
			ProceedButton->SetVisibility(ESlateVisibility::Collapsed);
		}
	}

	if (InviteButton)
	{
		if (PC && PC->HasAuthority())
		{
			InviteButton->SetVisibility(bSlot1Ready ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
		}
		else
		{
			InviteButton->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

