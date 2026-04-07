#include "MyPawn.h"
#include "MyPlayerController.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/SpringArmComponent.h"

AMyPawn::AMyPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
	SetRootComponent(CapsuleComp);
	CapsuleComp->InitCapsuleSize(42.0f, 96.0f);
	CapsuleComp->SetSimulatePhysics(false);

	MeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(CapsuleComp);
	MeshComp->SetSimulatePhysics(false);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->SetupAttachment(CapsuleComp);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = false;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;

	AutoPossessPlayer = EAutoReceiveInput::Player0;

	MoveInput = FVector2D::ZeroVector;
	LookInput = FVector2D::ZeroVector;
}

void AMyPawn::BeginPlay()
{
	Super::BeginPlay();
}

void AMyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!MoveInput.IsNearlyZero())
	{
		const FVector Forward = GetActorForwardVector();
		const FVector Right = GetActorRightVector();

		FVector MoveDirection = (Forward * MoveInput.Y) + (Right * MoveInput.X);
		MoveDirection.Z = 0.0f;
		MoveDirection = MoveDirection.GetSafeNormal();

		FVector DeltaLocation = MoveDirection * MoveSpeed * DeltaTime;

		AddActorWorldOffset(DeltaLocation, true);
	}

	if (!FMath::IsNearlyZero(LookInput.X))
	{
		FRotator DeltaYawRotation(0.0f, LookInput.X * YawSpeed * DeltaTime, 0.0f);
		AddActorLocalRotation(DeltaYawRotation);
	}

	if (!FMath::IsNearlyZero(LookInput.Y))
	{
		FRotator CurrentRotation = SpringArmComp->GetRelativeRotation();

		float NewPitch = CurrentRotation.Pitch - (LookInput.Y * PitchSpeed * DeltaTime);
		

		SpringArmComp->SetRelativeRotation(FRotator(NewPitch, 0.0f, 0.0f));
	}
}

void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	AMyPlayerController* MyPlayerController = Cast<AMyPlayerController>(GetController());

	if (EnhancedInput == nullptr || MyPlayerController == nullptr)
	{
		return;
	}

	if (MyPlayerController->MoveAction)
	{
		EnhancedInput->BindAction(
			MyPlayerController->MoveAction,
			ETriggerEvent::Triggered,
			this,
			&AMyPawn::Move
		);

		EnhancedInput->BindAction(
			MyPlayerController->MoveAction,
			ETriggerEvent::Completed,
			this,
			&AMyPawn::StopMove
		);

		EnhancedInput->BindAction(
			MyPlayerController->MoveAction,
			ETriggerEvent::Canceled,
			this,
			&AMyPawn::StopMove
		);
	}

	if (MyPlayerController->LookAction)
	{
		EnhancedInput->BindAction(
			MyPlayerController->LookAction,
			ETriggerEvent::Triggered,
			this,
			&AMyPawn::Look
		);

		EnhancedInput->BindAction(
			MyPlayerController->LookAction,
			ETriggerEvent::Completed,
			this,
			&AMyPawn::StopLook
		);

		EnhancedInput->BindAction(
			MyPlayerController->LookAction,
			ETriggerEvent::Canceled,
			this,
			&AMyPawn::StopLook
		);
	}
}

void AMyPawn::Move(const FInputActionValue& Value)
{
	MoveInput = Value.Get<FVector2D>();
}

void AMyPawn::Look(const FInputActionValue& Value)
{
	LookInput = Value.Get<FVector2D>();
}

void AMyPawn::StopMove(const FInputActionValue& Value)
{
	MoveInput = FVector2D::ZeroVector;
}

void AMyPawn::StopLook(const FInputActionValue& Value)
{
	LookInput = FVector2D::ZeroVector;
}