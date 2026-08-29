#include "SpaceAnomaly.h"
#include "MainGameState.h"
#include "GameFramework/Character.h"
#include "Components/PrimitiveComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AbsorbableActor.h"
#include "Math/UnrealMathUtility.h"

ASpaceAnomaly::ASpaceAnomaly()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	AnomalyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Black Hole"));
	SetRootComponent(AnomalyMesh);
	AnomalyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	InfluenceSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InfluenceSphere"));
	InfluenceSphere->SetupAttachment(RootComponent);
	InfluenceSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InfluenceSphere->SetCollisionResponseToAllChannels(ECR_Overlap);
	InfluenceSphere->InitSphereRadius(Mass * 6.0f);

	SchwarzschildSphere = CreateDefaultSubobject<USphereComponent>(TEXT("SchwarzchildSphere"));
	SchwarzschildSphere->SetupAttachment(RootComponent);
	SchwarzschildSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SchwarzschildSphere->SetCollisionResponseToAllChannels(ECR_Overlap);
	SchwarzschildSphere->InitSphereRadius(Mass * 1.25f);

	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->SetupAttachment(RootComponent);
	AudioComponent->bAutoActivate = false;

	ActiveDuration = 5.0f;
}

void ASpaceAnomaly::BeginPlay()
{
	Super::BeginPlay();

	if (!HasAuthority())
		return;

	if (AudioComponent && Audio)
	{
		AudioComponent->SetSound(Audio);
		AudioComponent->Play();
	}

	FTimerHandle LifetimeHandle;
	GetWorldTimerManager().SetTimer(LifetimeHandle, this, &ASpaceAnomaly::DestroyAnomaly, ActiveDuration, false);

	if (AnomalyType == EAnomalyType::WhiteHole)
	{
		FTimerHandle SpawnActorsHandle;
		GetWorldTimerManager().SetTimer(SpawnActorsHandle, this, &ASpaceAnomaly::SpawnNextStoredActor, SpawnInterval, true);
	}
}

void ASpaceAnomaly::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

}

void ASpaceAnomaly::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!HasAuthority())
		return;

	(AnomalyType == EAnomalyType::BlackHole) ? RunBlackHoleBehaviour(DeltaTime) : RunWhiteHoleBehaviour(DeltaTime);

}

void ASpaceAnomaly::DestroyAnomaly()
{
	Destroy();
}

void ASpaceAnomaly::RunBlackHoleBehaviour(float DeltaTime)
{
	TArray<AActor*> OverlappingActors;
	InfluenceSphere->GetOverlappingActors(OverlappingActors);

	AMainGameState* MainGS = GetWorld()->GetGameState<AMainGameState>();
	if (!MainGS)
		return;

	for (AActor* Actor : OverlappingActors)
	{
		if (!Actor || Actor->IsA<ASpaceAnomaly>()) continue;

		// Characters
		if (ACharacter* Character = Cast<ACharacter>(Actor))
		{
			FVector ToSingularity = GetActorLocation() - Character->GetActorLocation();
			float Dist = FMath::Max(ToSingularity.Size(), 1.0f);
			FVector Dir = ToSingularity / Dist;
			/*
			if (SchwarzschildSphere->IsOverlappingActor(Actor))
			{
				Character->SetActorHiddenInGame(true);
				Character->SetActorEnableCollision(false);
				Character->SetActorTickEnabled(false);
				Character->GetCharacterMovement()->DisableMovement();

				if (APlayerController* PC = Cast<APlayerController>(Character->GetController()))
					PC->DisableInput(PC);

				MainGS->AddStoredActor(Character);
				continue;
			}
			*/

			float PhotonSphereRadius = 3.0f * Mass;
			float PhotonMultiplier = (Dist < PhotonSphereRadius) ? FMath::Lerp(1.0f, 5.0f, 1.0f - (Dist / PhotonSphereRadius)) : 1.0f;

			float AccelMag = PullMultiplier * PhotonMultiplier * (Mass / FMath::Square(Dist));
			Character->LaunchCharacter(Dir * AccelMag * DeltaTime, false, false);
			continue;
		}


		AAbsorbableActor* Absorbable = Cast<AAbsorbableActor>(Actor);
		if (!Absorbable || Absorbable->IsAbsorbed()) continue;

		FVector ToSingularity = GetActorLocation() - Absorbable->Mesh->GetCenterOfMass();
		float Dist = ToSingularity.Size();
		FVector Dir = ToSingularity / FMath::Max(Dist, 1.0f);

		if (SchwarzschildSphere->IsOverlappingActor(Actor))
		{
			Absorbable->SetAbsorbed(true);
			MainGS->AddStoredActor(Actor);
			continue;
		}

		float PhotonSphereRadius = 3.0f * Mass;
		float PhotonMultiplier = (Dist < PhotonSphereRadius) ? FMath::Lerp(1.0f, 5.0f, 1.0f - (Dist / PhotonSphereRadius)) : 1.0f;

		// Force scaled by 10000 to compensate for cm units;
		// PullMultiplier is tuned in Blueprints at 10^7 range,
		// divided here for designer-friendly values
		float ForceMag = PullMultiplier * 10000.0f * PhotonMultiplier * (Mass / FMath::Square(Dist));

		Absorbable->Mesh->AddForceAtLocation(Dir * ForceMag, Absorbable->Mesh->GetCenterOfMass());
	}
}

void ASpaceAnomaly::RunWhiteHoleBehaviour(float DeltaTime)
{
	TArray<AActor*> OverlappingActors;
	InfluenceSphere->GetOverlappingActors(OverlappingActors);

	for (AActor* Actor : OverlappingActors)
	{
		if (!Actor || Actor->IsA<ASpaceAnomaly>()) continue;

		AAbsorbableActor* Absorbable = Cast<AAbsorbableActor>(Actor);
		if (!Absorbable || Absorbable->IsAbsorbed()) continue;

		FVector AwayFromSingularity = Absorbable->Mesh->GetCenterOfMass() - GetActorLocation();
		float Dist = FMath::Max(AwayFromSingularity.Size(), 1.0f);

		if (SchwarzschildSphere->IsOverlappingActor(Actor))
		{
			Absorbable->Mesh->AddImpulse((AwayFromSingularity / Dist) * EjectionForce * Absorbable->Mesh->GetMass(), NAME_None, true);
			continue;
		}

		float ForceMag = PullMultiplier * 10000.0f * (Mass / FMath::Square(Dist));

		Absorbable->Mesh->AddForceAtLocation((AwayFromSingularity / Dist) * ForceMag, Absorbable->Mesh->GetCenterOfMass());
	}
}

void ASpaceAnomaly::SpawnNextStoredActor()
{
	if (!HasAuthority()) return;

	AMainGameState* MainGS = GetWorld()->GetGameState<AMainGameState>();
	if (!MainGS || !MainGS->HasStoredActors()) return;

	AActor* Actor = nullptr;
	if (!MainGS->SpawnConsumedActor(Actor)) return;

	AAbsorbableActor* Absorbable = Cast<AAbsorbableActor>(Actor);
	if (!Absorbable) return;

	Absorbable->SetActorLocation(GetActorLocation());
	Absorbable->SetAbsorbed(false);

	Absorbable->Mesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
	Absorbable->Mesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);

	FVector RandomDir = FMath::VRand();
	RandomDir.Z = FMath::Abs(RandomDir.Z);
	RandomDir.Normalize();
	Absorbable->Mesh->AddImpulse(RandomDir * EjectionForce, NAME_None, true);

	/*
	if (ACharacter* Character = Cast<ACharacter>(Actor))
	{
		Character->GetCharacterMovement()->SetMovementMode(MOVE_Falling);

		if (APlayerController* PC = Cast<APlayerController>(Character->GetController()))
			PC->EnableInput(PC);

		FVector RandomDir = FMath::VRand();
		RandomDir.Z = FMath::Abs(RandomDir.Z);
		RandomDir.Normalize();
		Character->LaunchCharacter(RandomDir * EjectionForce, true, true);
		return;
	}
	*/

}

