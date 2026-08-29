#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "LobbyWidget.generated.h"

class UCommonButtonBase;
class UImage;
class UCommonTextBlock;

UCLASS()
class SINGULARITY_API ULobbyWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;

	UPROPERTY(meta = (BindWidget))
	UImage* Player1_Image;

	UPROPERTY(meta = (BindWidget))
	UImage* Player2_Image;

	UPROPERTY(meta = (BindWidget))
	UCommonTextBlock* Player1_Text;

	UPROPERTY(meta = (BindWidget))
	UCommonTextBlock* Player2_Text;

	UPROPERTY(meta = (BindWidget))
	UCommonButtonBase* ProceedButton;

	UPROPERTY(meta = (BindWidget))
	UCommonButtonBase* DisconnectButton;

	UPROPERTY(meta = (BindWidget))
	UCommonButtonBase* InviteButton;

	UFUNCTION()
	void OnClickedProceed();
	
	UFUNCTION()
	void OnClickedDisconnect();
	
	UFUNCTION()
	void OnClickedInvite();

public:
	UFUNCTION(BlueprintImplementableEvent)
	void HandleCharacterSelection();

private:
	void UpdateWidgetUI();

	void BindGameStateDelegates();
	FTimerHandle GameStatePollTimer;
};
