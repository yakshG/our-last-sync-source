#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "LaserTarget.generated.h"

UINTERFACE(MinimalAPI)
class ULaserTarget : public UInterface
{
	GENERATED_BODY()
};


class SINGULARITY_API ILaserTarget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent)
	void OnLaserHit();
};
