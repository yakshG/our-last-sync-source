#include "PauseGameWidget.h"
#include "RobotPlayerController.h"
#include "CommonButtonBase.h"
#include "CoreGameInstance.h"

void UPauseGameWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (ResumeButton) ResumeButton->OnClicked().AddUObject(this, &UPauseGameWidget::OnClickedResume);
	if (MainMenuButton) MainMenuButton->OnClicked().AddUObject(this, &UPauseGameWidget::OnClickedMainMenu);
}

void UPauseGameWidget::NativeDestruct()
{
	if (ResumeButton) ResumeButton->OnClicked().RemoveAll(this);
	if (MainMenuButton) MainMenuButton->OnClicked().RemoveAll(this);

	Super::NativeDestruct();
}

UWidget* UPauseGameWidget::NativeGetDesiredFocusTarget() const
{
	if (ResumeButton)
		return ResumeButton;

	return nullptr;
}

bool UPauseGameWidget::NativeOnHandleBackAction()
{
	OnClickedResume();

	return Super::NativeOnHandleBackAction();
}

void UPauseGameWidget::OnClickedResume()
{
	ARobotPlayerController* RobotPC = Cast<ARobotPlayerController>(GetOwningPlayer());
	if (RobotPC)
	{
		RobotPC->SetPauseState();
	}
}

void UPauseGameWidget::OnClickedMainMenu()
{
	UCoreGameInstance* CoreGI = GetGameInstance<UCoreGameInstance>();
	if (CoreGI)
	{
		CoreGI->ReturnToMainMenu();
		UE_LOG(LogTemp, Warning, TEXT("[PauseGameWidget] Returning to Main Menu."))
	}
}
