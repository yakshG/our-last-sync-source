#include "GameUIManager.h"
#include "GameplayWidget.h"
#include "ObserverPauseWidget.h"
#include "CommonActivatableWidget.h"
#include "MainGameState.h"
#include "GameFramework/PlayerState.h"
#include "RobotPlayerController.h"

void UGameUIManager::NativeConstruct()
{
	Super::NativeConstruct();

	UE_LOG(LogTemp, Warning, TEXT("[GameUIManager] NativeConstruct."));

	BindToGameStateDelegates();

	if (RootStack)
	{
		RootStack->OnDisplayedWidgetChanged().AddUObject(this, &UGameUIManager::HandleStackChanged);
	}
}

void UGameUIManager::BindToGameStateDelegates()
{
	AMainGameState* MainGS = GetWorld()->GetGameState<AMainGameState>();
	if (MainGS)
	{
		UE_LOG(LogTemp, Warning, TEXT("[GameUIManager] Binding to MainGameState's game pause delegate."));
		MainGS->OnGamePauseStateChanged.AddUObject(this, &UGameUIManager::SetGamePauseState);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[GameUIManager] GameState not ready. Polling again..."))
		GetWorld()->GetTimerManager().SetTimer(GameStatePollTimer, this, &UGameUIManager::BindToGameStateDelegates, 0.1f, false);
	}
}

void UGameUIManager::SetGamePauseState()
{
	UE_LOG(LogTemp, Warning, TEXT("[GameUIManager] SetPauseGameState called."))
	if (!RootStack) return;

	AMainGameState* MainGS = GetWorld()->GetGameState<AMainGameState>();
	if (!MainGS) return;

	APlayerState* LocalPlayerState = GetOwningPlayerState();
	APlayerState* Initiator = MainGS->InitPlayerState;

	if (Initiator == nullptr)
	{
		if (ObserverPauseHUD) ObserverPauseHUD->SetVisibility(ESlateVisibility::Collapsed);

		if (UCommonActivatableWidget* ActiveMenu = RootStack->GetActiveWidget())
		{
			RootStack->RemoveWidget(*RootStack->GetActiveWidget());
			UE_LOG(LogTemp, Warning, TEXT("[GameUIManager] Game unpaused. Popping the active widget."));
		}

		if (ARobotPlayerController* RobotPC = Cast<ARobotPlayerController>(GetOwningPlayer()))
		{
			RobotPC->SetInputGameMode();
		}
	}
	else if (Initiator == LocalPlayerState)
	{
		RootStack->AddWidget(PauseGameWidgetClass);
		UE_LOG(LogTemp, Warning, TEXT("[GameUIManager] This player paused. Pushing PauseGameWidget."));
	}
	else
	{
		if (ObserverPauseHUD) ObserverPauseHUD->SetVisibility(ESlateVisibility::HitTestInvisible);
		UE_LOG(LogTemp, Warning, TEXT("[GameUIManager] Another player paused. Pushing observer pause widget."));
	}
}

void UGameUIManager::HandleStackChanged(UCommonActivatableWidget* NewActiveWidget)
{
	if (!GameplayHUD) return;

	if (NewActiveWidget)
	{
		GameplayHUD->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		GameplayHUD->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
}
