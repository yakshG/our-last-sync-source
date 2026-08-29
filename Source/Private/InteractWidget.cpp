#include "InteractWidget.h"
#include "Components/Image.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

void UInteractWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (InteractBarImage)
	{
		InteractMID = InteractBarImage->GetDynamicMaterial();

		if (!InteractMID && RadialBarMaterial)
		{
			UE_LOG(LogTemp, Warning, TEXT("[InteractWidget] InteractMID not set. Creating it."))

			InteractMID = UMaterialInstanceDynamic::Create(RadialBarMaterial, this);
			InteractBarImage->SetBrushFromMaterial(InteractMID);
		}
	}
}

void UInteractWidget::UpdateWidgetVisibility(EWidgetState NewState)
{
	switch (NewState)
	{
	case EWidgetState::Hidden:
		UpdateWidgetVisibility(InteractImage, false);
		UpdateWidgetVisibility(ButtonImage, false);
		UpdateWidgetVisibility(InteractBarImage, false);
		break;
	case EWidgetState::PromptOnly:
		UpdateWidgetVisibility(InteractImage, true);
		UpdateWidgetVisibility(ButtonImage, false);
		UpdateWidgetVisibility(InteractBarImage, false);
		break;
	case EWidgetState::Interacting:
		UpdateWidgetVisibility(InteractImage, false);
		UpdateWidgetVisibility(ButtonImage, true);
		UpdateWidgetVisibility(InteractBarImage, true);
		break;
	}
}

void UInteractWidget::UpdateInteractPercent(float Percent)
{
	if (InteractMID)
	{
		InteractMID->SetScalarParameterValue("Percentage", Percent);
	}
}

void UInteractWidget::UpdateWidgetVisibility(UWidget* WidgetToShow, bool bVisible)
{
	if (WidgetToShow)
	{
		WidgetToShow->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}
