#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LaserBeam.generated.h"

UCLASS()
class SINGULARITY_API ALaserBeam : public AActor
{
	GENERATED_BODY()
	
public:	
	ALaserBeam();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser")
	float SegmentSize;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser")
	int32 MaxSegments;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser")
	TArray<FVector> SamplePoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BlackHole")
	FVector bhPos;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BlackHole")
	float bhMass = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BlackHole")
	float DisToBH = 0.f;

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "Laser")
	void CreateLightBeamPath(const FVector& Dir);
};
