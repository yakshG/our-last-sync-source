#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "DialogueStruct.h"
#include "GameplayWidget.generated.h"

UCLASS()
class SINGULARITY_API UGameplayWidget : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintImplementableEvent)
	void ShowDialogue(FDialogueStruct ActiveDialogue);

	UFUNCTION(BlueprintImplementableEvent)
	void HideDialogue();

	void HandleDialogueStateChanged();
};
