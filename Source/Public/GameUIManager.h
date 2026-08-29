#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "GameUIManager.generated.h"

class UCommonActivatableWidget;
class UPanelWidget;
class UGameplayWidget;
class UObserverPauseWidget;

UCLASS()
class SINGULARITY_API UGameUIManager : public UCommonUserWidget
{
	GENERATED_BODY()

private:
	void BindToGameStateDelegates();
	FTimerHandle GameStatePollTimer;

public:
	virtual void NativeConstruct() override;
	
	void SetGamePauseState();
	void HandleStackChanged(UCommonActivatableWidget* NewActiveWidget);

protected:
	UPROPERTY(meta = (BindWidget))
	UCommonActivatableWidgetStack* RootStack;

	UPROPERTY(EditAnywhere, Category = "Classes")
	TSubclassOf<UCommonActivatableWidget> PauseGameWidgetClass;

	UPROPERTY(meta = (BindWidget))
	UObserverPauseWidget* ObserverPauseHUD;
	
	UPROPERTY(meta = (BindWidget))
	UGameplayWidget* GameplayHUD;

};
