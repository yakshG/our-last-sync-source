#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SpaceAnomaly.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "BaseRobot.generated.h"

class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

UCLASS()
class SINGULARITY_API ABaseRobot : public ACharacter
{
	GENERATED_BODY()

private:
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* InteractAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* IMC_Movement;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* IMC_Ability;

public:
	ABaseRobot();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component")
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component")
	UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player")
	float LookOffset = 1.0f;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadOnly, Category = "Player")
	int32 RobotID = -1;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Ability")
	TSubclassOf<ASpaceAnomaly> AnomalyClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	AActor* ActorToPickUp = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	float LineTraceLength = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHasPickedUp = false;

	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* MoveSound;

	AActor* InteractableActor;

	UPrimitiveComponent* HeldPrimitive;

protected:
	virtual void BeginPlay() override;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	UFUNCTION(Server, Reliable)
	void Server_SpawnAnomaly(const FVector& SpawnLocation);

	UFUNCTION(Server, Reliable)
	void Server_UpdateInteractState(bool bIsInteracting);

private:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const;

	UFUNCTION(BlueprintCallable)
	void SpawnAnomaly();

	UFUNCTION(BlueprintCallable)
	void PickupDropObject();

	void PlayFootstepsAudio();
	void StopFootstepsAudio();

	
};
