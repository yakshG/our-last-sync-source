#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "InteractWidget.generated.h"

class UImage;
class UMaterialInstanceDynamic;
class UMaterialInterface;

UENUM(BlueprintType)
enum class EWidgetState : uint8
{
	Hidden,
	PromptOnly,
	Interacting
};

UCLASS()
class SINGULARITY_API UInteractWidget : public UCommonUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta = (BindWidget))
	UImage* InteractImage;

	UPROPERTY(meta = (BindWidget))
	UImage* ButtonImage;

	UPROPERTY(meta = (BindWidget))
	UImage* InteractBarImage;

	UPROPERTY(Transient)
	UMaterialInstanceDynamic* InteractMID;

	UPROPERTY(EditDefaultsOnly, Category = "Material")
	UMaterialInterface* RadialBarMaterial;

protected:
	virtual void NativeConstruct() override;

public:
	UFUNCTION(BlueprintCallable)
	void UpdateWidgetVisibility(EWidgetState NewState);

	UFUNCTION(BlueprintCallable)
	void UpdateInteractPercent(float Percent);

private:
	void UpdateWidgetVisibility(UWidget* WidgetToShow, bool bVisible);
	
};
