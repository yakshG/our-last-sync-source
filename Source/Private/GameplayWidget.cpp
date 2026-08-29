#include "GameplayWidget.h"
#include "MainGameState.h"

void UGameplayWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UE_LOG(LogTemp, Warning, TEXT("[GameplayWidget] NativeConstruct"));

	AMainGameState* MainGS = GetWorld()->GetGameState<AMainGameState>();
	if (MainGS)
	{
		MainGS->OnDialogueStateChanged.AddUObject(this, &UGameplayWidget::HandleDialogueStateChanged);
	}
}

void UGameplayWidget::NativeDestruct()
{
	AMainGameState* MainGS = GetWorld()->GetGameState<AMainGameState>();
	if (MainGS)
	{
		MainGS->OnDialogueStateChanged.RemoveAll(this);
	}

	Super::NativeDestruct();
}

void UGameplayWidget::HandleDialogueStateChanged()
{
	AMainGameState* MainGS = GetWorld()->GetGameState<AMainGameState>();
	if (MainGS->IsDialogueActive())
	{
		ShowDialogue(MainGS->GetActiveDialogue());
	}
	else
	{
		HideDialogue();
	}
}
