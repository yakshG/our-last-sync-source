#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "Styling/SlateBrush.h"
#include "PlayerTokenWidget.generated.h"

class UCommonButtonBase;
class UImage;
class UCommonTextBlock;
class ALobbyPlayerState;

UCLASS()
class SINGULARITY_API UPlayerTokenWidget : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	void UpdateFromPlayerState(ALobbyPlayerState* InPlayerState);

	void TryMoveSelection(int32 Direction);

	FORCEINLINE ALobbyPlayerState* GetBoundPlayerState() const { return BoundPS; }

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	UCommonTextBlock* PlayerNameText;

	UPROPERTY(meta = (BindWidget))
	UCommonTextBlock* StatusText;

	UPROPERTY(meta = (BindWidget))
	FText FallbackPlayerName;

	UPROPERTY(meta = (BindWidget))
	UImage* BGImage;

	UPROPERTY(meta = (BindWidget))
	UCommonButtonBase* LeftArrowButton;

	UPROPERTY(meta = (BindWidget))
	UCommonButtonBase* RightArrowButton;

	UPROPERTY(EditDefaultsOnly, Category = "Visuals")
	FLinearColor UnlockedColor = FLinearColor(0.2f, 0.2f, 0.2f, 1.0f);

	UPROPERTY(EditDefaultsOnly, Category = "Visuals")
	FLinearColor LockedColor = FLinearColor(0.0f, 0.8f, 0.3f, 1.0f);

	UPROPERTY(EditDefaultsOnly, Category = "Layout Configuration")
	float LeftColumnX = -400.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Layout Configuration")
	float CenterColumnX = 0.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Layout Configuration")
	float RightColumnX = 400.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Animation Settings")
	float InterpSpeed = 15.0f;

private:
	UFUNCTION()
	void OnLeftArrowClicked();

	UFUNCTION()
	void OnRightArrowClicked();

	UPROPERTY()
	ALobbyPlayerState* BoundPS = nullptr;

	float TargetX = 0.0f;
};
