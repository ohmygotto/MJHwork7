#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "MyPawn.generated.h"

class UCapsuleComponent;
class USkeletalMeshComponent;
class USpringArmComponent;
class UCameraComponent;

UCLASS()
class MJHWORK7_API AMyPawn : public APawn
{
	GENERATED_BODY()

public:
	AMyPawn();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UCapsuleComponent* CapsuleComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	USkeletalMeshComponent* MeshComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	USpringArmComponent* SpringArmComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UCameraComponent* CameraComp;

private:
	UPROPERTY(EditAnywhere, Category = "Movement")
	float MoveSpeed = 500.0f;

	UPROPERTY(EditAnywhere, Category = "Rotation")
	float YawSpeed = 100.0f;

	UPROPERTY(EditAnywhere, Category = "Rotation")
	float PitchSpeed = 100.0f;

	UPROPERTY(EditAnywhere, Category = "Rotation")
	float MinPitch = -60.0f;

	UPROPERTY(EditAnywhere, Category = "Rotation")
	float MaxPitch = 60.0f;

private:
	FVector2D MoveInput;
	FVector2D LookInput;

private:
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	void StopMove(const FInputActionValue& Value);
	void StopLook(const FInputActionValue& Value);
};