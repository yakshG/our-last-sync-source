#include "LaserBeam.h"
#include "DrawDebugHelpers.h"
#include "Components/ArrowComponent.h"
#include "LaserTarget.h"
#include "Kismet/GameplayStatics.h"

ALaserBeam::ALaserBeam()
{
 	PrimaryActorTick.bCanEverTick = false;

	MaxSegments = 100;
	SegmentSize = 50.0f;
}

void ALaserBeam::BeginPlay()
{
	Super::BeginPlay();
		
}

void ALaserBeam::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

