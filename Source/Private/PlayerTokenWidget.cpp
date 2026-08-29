#include "PlayerTokenWidget.h"
#include "CommonButtonBase.h"
#include "Components/Image.h"
#include "CommonTextBlock.h"
#include "LobbyPlayerState.h"
#include "LobbyPlayerController.h"

void UPlayerTokenWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (LeftArrowButton) LeftArrowButton->OnClicked().AddUObject(this, &UPlayerTokenWidget::OnLeftArrowClicked);
	if (RightArrowButton) RightArrowButton->OnClicked().AddUObject(this, &UPlayerTokenWidget::OnRightArrowClicked);
}

void UPlayerTokenWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	FWidgetTransform CurrentTransform = GetRenderTransform();
	CurrentTransform.Translation.X = FMath::FInterpTo(CurrentTransform.Translation.X, TargetX, InDeltaTime, InterpSpeed);
	SetRenderTransform(CurrentTransform);
}

void UPlayerTokenWidget::UpdateFromPlayerState(ALobbyPlayerState* InPlayerState)
{
	BoundPS = InPlayerState;

	if (!BoundPS)
	{
		SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	SetVisibility(ESlateVisibility::Visible);

	if (PlayerNameText)
	{
		FString NativeName = BoundPS->GetPlayerName();
		PlayerNameText->SetText(NativeName.IsEmpty() ? FallbackPlayerName : FText::FromString(NativeName));
	}

	const int32 HoverIndex = BoundPS->HoveredRobotIndex;
	const bool bIsConfirmed = BoundPS->bConfirmed;

	UE_LOG(LogTemp, Warning, TEXT("Updating widgets from player state. HoverIndex: %d"), HoverIndex);

	if (BGImage)
		BGImage->SetColorAndOpacity(bIsConfirmed ? LockedColor : UnlockedColor);

	if (StatusText)
		StatusText->SetText(bIsConfirmed ? FText::FromString(TEXT("READY")) : (HoverIndex != 1) ? FText::FromString(TEXT("SELECT")) : FText::GetEmpty());

	switch (HoverIndex)
	{
	case 0:
		TargetX = LeftColumnX;
		if (LeftArrowButton)  LeftArrowButton->SetVisibility(ESlateVisibility::Collapsed);
		if (RightArrowButton) RightArrowButton->SetVisibility(bIsConfirmed ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
		break;
	case 1:
		TargetX = CenterColumnX;
		if (LeftArrowButton)  LeftArrowButton->SetVisibility(bIsConfirmed ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
		if (RightArrowButton) RightArrowButton->SetVisibility(bIsConfirmed ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
		break;
	case 2:
		TargetX = RightColumnX;
		if (LeftArrowButton)  LeftArrowButton->SetVisibility(bIsConfirmed ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
		if (RightArrowButton) RightArrowButton->SetVisibility(ESlateVisibility::Collapsed);
		break;
	}
}

void UPlayerTokenWidget::TryMoveSelection(int32 Direction)
{
	if (BoundPS && !BoundPS->bConfirmed)
	{
		if (ALobbyPlayerController* PC = Cast<ALobbyPlayerController>(GetOwningPlayer()))
		{
			PC->Server_MoveCharSelection(Direction);
		}
	}
}

void UPlayerTokenWidget::OnLeftArrowClicked()
{
	ALobbyPlayerState* LocalPS = GetOwningPlayerState<ALobbyPlayerState>();
	if (LocalPS && LocalPS == BoundPS && !LocalPS->bConfirmed)
	{
		TryMoveSelection(-1);
	}
}

void UPlayerTokenWidget::OnRightArrowClicked()
{
	ALobbyPlayerState* LocalPS = GetOwningPlayerState<ALobbyPlayerState>();
	if (LocalPS && LocalPS == BoundPS && !LocalPS->bConfirmed)
	{
		TryMoveSelection(1);
	}
}
