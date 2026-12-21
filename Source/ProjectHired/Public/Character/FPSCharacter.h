// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "FPSCharacter.generated.h"

class UAnimBlueprint;
class UInputMappingContext;
class UInputAction;
class UCameraComponent;
struct FInputActionValue;

UCLASS()
class PROJECTHIRED_API AFPSCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AFPSCharacter();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	void StartSprint();
	void StopSprint();
	void CrouchPressed();
	void CrouchReleased();
	void UpdateMovementSpeed();

	UPROPERTY(VisibleAnywhere, Category = Camera)
	TObjectPtr<UCameraComponent> FirstPersonCameraComponent;

	UPROPERTY(VisibleAnywhere, Category = Mesh)
	TObjectPtr<USkeletalMeshComponent> FirstPersonMeshComponent;

	UPROPERTY(EditAnywhere, Category = Camera)
	FVector FirstPersonCameraOffset = FVector(2.8f, 5.9f, 0.0f);

	UPROPERTY(EditAnywhere, Category = Camera)
	float FirstPersonFieldOfView = 70.0f;

	UPROPERTY(EditAnywhere, Category = Camera)
	float FirstPersonScale = 0.6f;

	UPROPERTY(EditAnywhere, Category = Animation)
	TObjectPtr<UAnimBlueprint> FirstPersonDefaultAnim;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputMappingContext> FirstPersonContext;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> CrouchAction;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// 이동 속도
	UPROPERTY(EditAnywhere, Category = "Movement|Speed")
	float WalkSpeed = 500.0f;

	UPROPERTY(EditAnywhere, Category = "Movement|Speed")
	float SprintSpeed = 800.0f;

	UPROPERTY(EditAnywhere, Category = "Movement|Speed")
	float CrouchSpeed = 200.0f;

	// 앉기 설정
	UPROPERTY(EditAnywhere, Category = "Movement|Crouch")
	float CrouchedCapsuleHalfHeight = 60.0f;

	UPROPERTY(EditAnywhere, Category = "Movement|Crouch")
	float CrouchViewOffset = 0.0f;      // 앉았을 때 시점이 내려가는 거리

	UPROPERTY(EditAnywhere, Category = "Movement|Crouch")
	float CrouchInterpSpeed = 10.0f;     // 시점 전환 속도

	UPROPERTY(EditAnywhere, Category = "Movement|Crouch")
	bool bToggleCrouch = false;          // true: 토글, false: 누르고 있는 동안만

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	bool bIsSprinting = false;

private:
	float DefaultFirstPersonMeshZ = 0.0f;
	float CurrentCrouchOffset = 0.0f;
};
