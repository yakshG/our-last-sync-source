#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AbsorbableActor.generated.h"

UCLASS()
class SINGULARITY_API AAbsorbableActor : public AActor
{
	GENERATED_BODY()
	
public:
	AAbsorbableActor();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	//server-only
	void SetAbsorbed(bool bNewValue);

	bool IsAbsorbed() const { return bAbsorbed; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(ReplicatedUsing = OnRep_Absorbed)
	bool bAbsorbed = false;

	void ApplyAbsorbedState();

	UFUNCTION()
	void OnRep_Absorbed();

};
