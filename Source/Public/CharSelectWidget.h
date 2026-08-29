#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CharSelectWidget.generated.h"

class UCommonButtonBase;
class UWidget;
class UPlayerTokenWidget;

UCLASS()
class SINGULARITY_API UCharSelectWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;

	void UpdateSelectionWidgets();

	UPROPERTY(meta = (BindWidget))
	UCommonButtonBase* StartButton;

	UPROPERTY(meta = (BindWidget))
	UCommonButtonBase* BackButton;

	UPROPERTY(meta = (BindWidget))
	UPlayerTokenWidget* Player1_Token;

	UPROPERTY(meta = (BindWidget))
	UPlayerTokenWidget* Player2_Token;

private:
	void OnClickedStart();
	void OnClickedBack();
	void HandleReturnToLobby();
	void HandlePlayerArrayChanged();

	UPlayerTokenWidget* GetLocalPlayerToken();

	void ShowWidget(UWidget * WidgetToShow);
	void HideWidget(UWidget * WidgetToHide);
};
