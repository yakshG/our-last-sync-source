#include "BaseRobot.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Actor.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/GameplayStatics.h"
#include "Interact.h"
#include "Net/UnrealNetwork.h"
#include "Door.h"

ABaseRobot::ABaseRobot()
{
 	PrimaryActorTick.bCanEverTick = true;
	
	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);

	GetCharacterMovement()->JumpZVelocity = 600.0f;
	GetCharacterMovement()->AirControl = 0.2f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);

	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->SetupAttachment(RootComponent);
	AudioComponent->bAutoActivate = false;

}

void ABaseRobot::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(IMC_Movement, 0);
			Subsystem->AddMappingContext(IMC_Ability, 1);
		}
	}

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast <UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABaseRobot::Move);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &ABaseRobot::StopFootstepsAudio);

		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABaseRobot::Look);

		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ABaseRobot::Server_UpdateInteractState, true);
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Completed, this, &ABaseRobot::Server_UpdateInteractState, false);
	}

}

void ABaseRobot::BeginPlay()
{
	Super::BeginPlay();

}

void ABaseRobot::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ABaseRobot, RobotID);
}

void ABaseRobot::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, MovementVector.Y);
	AddMovementInput(RightDirection, MovementVector.X);

	PlayFootstepsAudio();
}

void ABaseRobot::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	AddControllerYawInput(LookAxisVector.X * LookOffset);
	AddControllerPitchInput(LookAxisVector.Y * LookOffset);

}

void ABaseRobot::Server_UpdateInteractState_Implementation(bool bIsInteracting)
{
	if (InteractableActor)
	{
		ADoor* Door = Cast<ADoor>(InteractableActor);
		if (Door)
			Door->SetInteractState(RobotID, bIsInteracting);
		else
			UE_LOG(LogTemp, Warning, TEXT("[BaseRobot] Door doesn't exist."))
	}
}

void ABaseRobot::SpawnAnomaly()
{

	FVector Start = FollowCamera->GetComponentLocation();
	FVector End = Start + FollowCamera->GetForwardVector() * LineTraceLength;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	FVector SpawnLocation = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) ? Hit.ImpactPoint + Hit.ImpactNormal * 60.f : End;

	if (!HasAuthority())
	{
		Server_SpawnAnomaly(SpawnLocation);
		return;
	}

	if (AnomalyClass)
	{
		GetWorld()->SpawnActor<ASpaceAnomaly>(AnomalyClass, SpawnLocation, FRotator::ZeroRotator);
	}
}

void ABaseRobot::Server_SpawnAnomaly_Implementation(const FVector& SpawnLocation)
{
	if (AnomalyClass)
	{
		GetWorld()->SpawnActor<ASpaceAnomaly>(AnomalyClass, SpawnLocation, FRotator::ZeroRotator);
	}
}

void ABaseRobot::PickupDropObject()
{
	if (!FollowCamera) return;

	if (!bHasPickedUp)
	{
		FVector Start = FollowCamera->GetComponentLocation() + FVector(0.f, 0.f, -100.f);
		FVector End = Start + (FollowCamera->GetForwardVector() * LineTraceLength);

		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);

		bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECollisionChannel::ECC_Visibility, Params);
		if (bHit && Hit.GetActor() && Hit.GetActor()->GetClass()->ImplementsInterface(UInteract::StaticClass()))
		{
			ActorToPickUp = Hit.GetActor();
			bHasPickedUp = true;
			if (IsValid(ActorToPickUp))
			{
				HeldPrimitive = Cast<UPrimitiveComponent>(ActorToPickUp->GetRootComponent());
				if (HeldPrimitive)
				{
					HeldPrimitive->SetSimulatePhysics(false);
					HeldPrimitive->SetEnableGravity(false);

					ActorToPickUp->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
					UE_LOG(LogTemp, Warning, TEXT("picked up an interactable actor"));
				}
			}
		}
	}

	else
	{
		if (IsValid(ActorToPickUp))
		{
			if (HeldPrimitive)
			{
				HeldPrimitive->SetSimulatePhysics(true);
				HeldPrimitive->SetEnableGravity(true);
			}
			ActorToPickUp->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
			ActorToPickUp = nullptr;
			bHasPickedUp = false;
			UE_LOG(LogTemp, Warning, TEXT("actor detached!"));
		}
	}
}

void ABaseRobot::PlayFootstepsAudio()
{
	if (AudioComponent && MoveSound)
	{
		if (!AudioComponent->IsPlaying())
		{
			AudioComponent->SetSound(MoveSound);
			AudioComponent->Play();

			UE_LOG(LogTemp, Warning, TEXT("[BaseRobot: playing footsteps."));
		}
	}
}

void ABaseRobot::StopFootstepsAudio()
{
	if (AudioComponent && AudioComponent->IsPlaying())
	{
		AudioComponent->Stop();
		UE_LOG(LogTemp, Warning, TEXT("[BaseRobot: stopping footsteps."));
	}
}
