#include "AbsorbableActor.h"
#include "Net/UnrealNetwork.h"

AAbsorbableActor::AAbsorbableActor()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	Mesh->SetSimulatePhysics(true);
	Mesh->SetIsReplicated(true);
}

void AAbsorbableActor::BeginPlay()
{
	Super::BeginPlay();
	
}

void AAbsorbableActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AAbsorbableActor, bAbsorbed);
}

void AAbsorbableActor::OnRep_Absorbed()
{
	ApplyAbsorbedState();
}

void AAbsorbableActor::SetAbsorbed(bool bNewValue)
{
	bAbsorbed = bNewValue;
	ApplyAbsorbedState();
}

void AAbsorbableActor::ApplyAbsorbedState()
{
	SetActorHiddenInGame(bAbsorbed);
	SetActorEnableCollision(!bAbsorbed);
	Mesh->SetCollisionEnabled(bAbsorbed ? ECollisionEnabled::NoCollision : ECollisionEnabled::QueryAndPhysics);
	Mesh->SetSimulatePhysics(!bAbsorbed);
}