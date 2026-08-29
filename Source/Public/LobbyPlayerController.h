#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CommonUserWidget.h"
#include "InputActionValue.h"
#include "LobbyPlayerController.generated.h"

class UInputAction;
class UInputMappingContext;

UCLASS()
class SINGULARITY_API ALobbyPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	virtual void SetupInputComponent() override;

	UFUNCTION(Server, Reliable)
	void Server_MoveCharSelection(int32 Direction);

	UFUNCTION(Server, Reliable)
	void Server_ToggleSelection();

protected:
	virtual void BeginPlay() override;
	virtual void ReceivedPlayer() override;


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* LobbyMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Left;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Right;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Thumstick_X;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_ToggleSel;

	bool bCanMoveSelection = true;

	void OnInputLeft();
	void OnInputRight();
	void OnInputSelect();
	void OnInputThumstickX(const FInputActionValue& Value);

	void CreateLobbyWidget();

private:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonUserWidget> LobbyWidgetClass;

	UCommonUserWidget* LobbyWidget;
};
