#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "PauseGameWidget.generated.h"

class UCommonButtonBase;

UCLASS()
class SINGULARITY_API UPauseGameWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	virtual bool NativeOnHandleBackAction() override;

protected:
	UPROPERTY(meta = (BindWidget))
	UCommonButtonBase* ResumeButton;

	UPROPERTY(meta = (BindWidget))
	UCommonButtonBase* MainMenuButton;

private:
	void OnClickedResume();
	void OnClickedMainMenu();
};
