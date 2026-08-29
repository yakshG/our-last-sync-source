#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Door.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UBoxComponent;
class UWidgetComponent;
class UInteractWidget;

UENUM(BlueprintType)
enum class EDoorState : uint8
{
	Locked,
	BeingInteracted,
	Unlocked
};

UCLASS()
class SINGULARITY_API ADoor : public AActor
{
	GENERATED_BODY()

private:
	UPROPERTY(ReplicatedUsing = OnRep_StateChanged)
	EDoorState CurrentState = EDoorState::Locked;

	bool bIsP0Holding = false;
	bool bIsP1Holding = false;

	float TotalTimeInteracted = 0.0f;
	float P0InteractionTime = 0.0f;
	float P1InteractionTime = 0.0f;

	bool bIsP0Overlapping = false;
	bool bIsP1Overlapping = false;

	void InstantiateWidgets();

	FTimerHandle InteractionTimerHandle;
	void EvaluateInteraction();
	void CheckAndLockDoor();
	
protected:
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* DefaultRoot;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBoxComponent* MainTriggerBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* LeftDoor;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* RightDoor;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* LeftTerminal;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* RightTerminal;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBoxComponent* LeftTriggerBox;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBoxComponent* RightTriggerBox;

	UPROPERTY(EditAnywhere, Category = "Components")
	UWidgetComponent* LeftWidgetComp;

	UPROPERTY(EditAnywhere, Category = "Components")
	UWidgetComponent* RightWidgetComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widgets")
	UInteractWidget* LeftInteractWidget;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widgets")
	UInteractWidget* RightInteractWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door")
	float DoorSpeed = 0.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Door")
	float InteractionFrequency = 0.0f;

	UFUNCTION()
	void OnMainTriggerOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnMainTriggerOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION()
	void OnLeftTriggerOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnLeftTriggerOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION()
	void OnRightTriggerOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnRightTriggerOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION(BlueprintImplementableEvent)
	void OpenDoors();

	UFUNCTION()
	void OnRep_StateChanged();

public:
	ADoor();
	void SetInteractState(int RobotID, bool IsInteracting);


};
