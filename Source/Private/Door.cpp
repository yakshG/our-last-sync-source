#include "Door.h"
#include "InteractWidget.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/WidgetComponent.h"
#include "BaseRobot.h"
#include "Net/UnrealNetwork.h"

ADoor::ADoor()
{
	PrimaryActorTick.bCanEverTick = false;

	DefaultRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultRoot"));
	RootComponent = DefaultRoot;

	MainTriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	MainTriggerBox->SetupAttachment(DefaultRoot);

	LeftDoor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftDoor"));
	LeftDoor->SetupAttachment(DefaultRoot);

	RightDoor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightDoor"));
	RightDoor->SetupAttachment(DefaultRoot);

	LeftTerminal = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftTerminal"));
	LeftTerminal->SetupAttachment(DefaultRoot);

	LeftTriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("LeftTriggerBox"));
	LeftTriggerBox->SetupAttachment(LeftTerminal);

	LeftWidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("LeftWidgetComp"));
	LeftWidgetComp->SetupAttachment(LeftTerminal);

	RightTerminal = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightTerminal"));
	RightTerminal->SetupAttachment(DefaultRoot);

	RightTriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("RightTriggerBox"));
	RightTriggerBox->SetupAttachment(RightTerminal);

	RightWidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("RightWidgetComp"));
	RightWidgetComp->SetupAttachment(RightTerminal);
}

void ADoor::BeginPlay()
{
	Super::BeginPlay();

	InstantiateWidgets();

	MainTriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnMainTriggerOverlapBegin);
	MainTriggerBox->OnComponentEndOverlap.AddDynamic(this, &ADoor::OnMainTriggerOverlapEnd);

	LeftTriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnLeftTriggerOverlapBegin);
	LeftTriggerBox->OnComponentEndOverlap.AddDynamic(this, &ADoor::OnLeftTriggerOverlapEnd);

	RightTriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnRightTriggerOverlapBegin);
	RightTriggerBox->OnComponentEndOverlap.AddDynamic(this, &ADoor::OnRightTriggerOverlapEnd);

	GetWorld()->GetTimerManager().SetTimer(InteractionTimerHandle, this, &ADoor::EvaluateInteraction, InteractionFrequency, true);
	GetWorld()->GetTimerManager().PauseTimer(InteractionTimerHandle);
}

void ADoor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADoor, CurrentState);
}

void ADoor::InstantiateWidgets()
{
	if (LeftWidgetComp)
	{
		LeftWidgetComp->InitWidget();
		LeftInteractWidget = Cast<UInteractWidget>(LeftWidgetComp->GetUserWidgetObject());
	}

	if (RightWidgetComp)
	{
		RightWidgetComp->InitWidget();
		RightInteractWidget = Cast<UInteractWidget>(RightWidgetComp->GetUserWidgetObject());
	}

	if (!LeftInteractWidget || !RightInteractWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("[Door] InteractWidgets not valid."))
	}

	LeftInteractWidget->UpdateWidgetVisibility(EWidgetState::Hidden);
	RightInteractWidget->UpdateWidgetVisibility(EWidgetState::Hidden);
}

void ADoor::OnMainTriggerOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ABaseRobot* Player = Cast<ABaseRobot>(OtherActor);
	if (Player)
	{
		switch (Player->RobotID)
		{
		case 0:
			LeftInteractWidget->UpdateWidgetVisibility(EWidgetState::PromptOnly);
			UE_LOG(LogTemp, Warning, TEXT("[Door] Main Trigger overlap begin for robot 0."))
			break;
		case 1:
			RightInteractWidget->UpdateWidgetVisibility(EWidgetState::PromptOnly);
			UE_LOG(LogTemp, Warning, TEXT("[Door] Main Trigger overlap begin for robot 1."))
			break;
		}
	}
}

void ADoor::OnMainTriggerOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ABaseRobot* Player = Cast<ABaseRobot>(OtherActor);
	if (Player)
	{
		switch (Player->RobotID)
		{
		case 0:
			LeftInteractWidget->UpdateWidgetVisibility(EWidgetState::Hidden);
			UE_LOG(LogTemp, Warning, TEXT("[Door] Main Trigger overlap end for robot 0."))
			break;
		case 1:
			RightInteractWidget->UpdateWidgetVisibility(EWidgetState::Hidden);
			UE_LOG(LogTemp, Warning, TEXT("[Door] Main Trigger overlap end for robot 1."))
			break;
		}
	}
}

void ADoor::OnLeftTriggerOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ABaseRobot* Player = Cast<ABaseRobot>(OtherActor);
	if (Player && Player->RobotID == 0)
	{
		Player->InteractableActor = this;
		LeftInteractWidget->UpdateWidgetVisibility(EWidgetState::Interacting);

		if (HasAuthority())
		{
			bIsP0Overlapping = true;
			if (CurrentState == EDoorState::Locked)
			{
				CurrentState = EDoorState::BeingInteracted;
				OnRep_StateChanged();
			}
		}
	}
}

void ADoor::OnLeftTriggerOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (CurrentState == EDoorState::Unlocked) return;

	ABaseRobot* Player = Cast<ABaseRobot>(OtherActor);
	if (Player && Player->RobotID == 0)
	{
		Player->InteractableActor = nullptr;
		bIsP0Holding = false;

		LeftInteractWidget->UpdateWidgetVisibility(EWidgetState::PromptOnly);

		if (HasAuthority())
		{
			bIsP0Overlapping = false;
			CheckAndLockDoor();
		}
	}
}

void ADoor::OnRightTriggerOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ABaseRobot* Player = Cast<ABaseRobot>(OtherActor);
	if (Player && Player->RobotID == 1)
	{
		Player->InteractableActor = this;
		RightInteractWidget->UpdateWidgetVisibility(EWidgetState::Interacting);

		if (HasAuthority())
		{
			bIsP1Overlapping = true;
			if (CurrentState == EDoorState::Locked)
			{
				CurrentState = EDoorState::BeingInteracted;
				OnRep_StateChanged();
			}
		}
	}
}

void ADoor::OnRightTriggerOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (CurrentState == EDoorState::Unlocked) return;

	ABaseRobot* Player = Cast<ABaseRobot>(OtherActor);
	if (Player && Player->RobotID == 1)
	{
		Player->InteractableActor = nullptr;
		bIsP1Holding = false;

		RightInteractWidget->UpdateWidgetVisibility(EWidgetState::PromptOnly);

		if (HasAuthority())
		{
			bIsP1Overlapping = false;
			CheckAndLockDoor();
		}
	}
}

void ADoor::OnRep_StateChanged()
{
	switch (CurrentState)
	{
	case EDoorState::Unlocked:
		GetWorld()->GetTimerManager().ClearTimer(InteractionTimerHandle);

		if (MainTriggerBox) MainTriggerBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		if (LeftTriggerBox) LeftTriggerBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		if (RightTriggerBox) RightTriggerBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		if (LeftWidgetComp) LeftWidgetComp->SetVisibility(false);
		if (RightWidgetComp) RightWidgetComp->SetVisibility(false);

		if (LeftInteractWidget) LeftInteractWidget->UpdateWidgetVisibility(EWidgetState::Hidden); //[cite: 1, 5]
		if (RightInteractWidget) RightInteractWidget->UpdateWidgetVisibility(EWidgetState::Hidden); //[cite: 1, 5]

		UE_LOG(LogTemp, Warning, TEXT("[Door] Door State: Unlocked"));
		OpenDoors();
		break;
	case EDoorState::BeingInteracted:
		UE_LOG(LogTemp, Warning, TEXT("[Door] Door State: BeingInteracted"));
		GetWorld()->GetTimerManager().UnPauseTimer(InteractionTimerHandle);
		break;
	case EDoorState::Locked:
		UE_LOG(LogTemp, Warning, TEXT("[Door] Door State: Locked"));
		GetWorld()->GetTimerManager().PauseTimer(InteractionTimerHandle);
		break;
	}
}

void ADoor::SetInteractState(int RobotID, bool IsInteracting)
{
	switch (RobotID)
	{
	case 0:
		bIsP0Holding = IsInteracting;
		UE_LOG(LogTemp, Warning, TEXT("[Door] P0 Interaction State: %d."), bIsP0Holding);
		break;
	case 1:
		bIsP1Holding = IsInteracting;
		UE_LOG(LogTemp, Warning, TEXT("[Door] P1 Interaction State: %d."), bIsP1Holding);
		break;
	}
}

void ADoor::EvaluateInteraction()
{
	TotalTimeInteracted = P0InteractionTime + P1InteractionTime;
	
	LeftInteractWidget->UpdateInteractPercent(TotalTimeInteracted);
	RightInteractWidget->UpdateInteractPercent(TotalTimeInteracted);

	if (TotalTimeInteracted >= 1.0f)
	{
		GetWorld()->GetTimerManager().PauseTimer(InteractionTimerHandle);

		CurrentState = EDoorState::Unlocked;

		if (HasAuthority())
			OnRep_StateChanged();
	}
	else
	{
		if (bIsP0Holding)
			P0InteractionTime = FMath::Clamp(P0InteractionTime + 0.05f, 0.0f, 0.5f);
		else
			P0InteractionTime = 0.0f;

		if (bIsP1Holding)
			P1InteractionTime = FMath::Clamp(P1InteractionTime + 0.05f, 0.0f, 0.5f);
		else
			P1InteractionTime = 0.0f;
	}
}

void ADoor::CheckAndLockDoor()
{
	if (!bIsP0Overlapping && !bIsP1Overlapping && CurrentState == EDoorState::BeingInteracted)
	{
		CurrentState = EDoorState::Locked;
		P0InteractionTime = 0.0f;
		P1InteractionTime = 0.0f;

		OnRep_StateChanged();
	}
}

