// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/FPSCharacter.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Animation/AnimBlueprint.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AFPSCharacter::AFPSCharacter()
{
    // Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    // CapsuleHeigtSet
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 90.0f);
        
    // 1인칭 메시 (팔)
    FirstPersonMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FirstPersonMesh"));
    FirstPersonMeshComponent->SetupAttachment(GetMesh());
    FirstPersonMeshComponent->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
    FirstPersonMeshComponent->SetCollisionProfileName(FName("NoCollision"));

    // 3인칭 메시: 뒤로 20만큼 오프셋 (발 위치 및 그림자 기준)
    GetMesh()->SetRelativeLocation(FVector(-20.0f, 0.0f, -90.0f));
    GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
    // 3인칭 메시는 일반 월드 오브젝트로 취급
    GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

    // 카메라: head 소켓에 부착
    FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCameraComponent->SetupAttachment(FirstPersonMeshComponent, FName("head"));
    FirstPersonCameraOffset = FVector(2.8f, 25.0f, 0.0f);
    FirstPersonCameraComponent->SetRelativeLocationAndRotation(FirstPersonCameraOffset, FRotator(0.0f, 90.0f, -90.0f));
    FirstPersonCameraComponent->bUsePawnControlRotation = true;

    // First Person Rendering (팔/무기 클리핑 방지)
    FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
    FirstPersonCameraComponent->bEnableFirstPersonScale = true;
    FirstPersonCameraComponent->FirstPersonFieldOfView = FirstPersonFieldOfView;
    FirstPersonCameraComponent->FirstPersonScale = FirstPersonScale;

    UCharacterMovementComponent* MoveComp = GetCharacterMovement();
    MoveComp->GetNavAgentPropertiesRef().bCanCrouch = true;   // 앉기 허용
    MoveComp->SetCrouchedHalfHeight(CrouchedCapsuleHalfHeight);
}

// Called when the game starts or when spawned
void AFPSCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (FirstPersonMeshComponent)
    {
        DefaultFirstPersonMeshZ = FirstPersonMeshComponent->GetRelativeLocation().Z;

        // 상체(목·머리)가 카메라를 가리지 않도록 숨김 처리
        FirstPersonMeshComponent->HideBoneByName(FName("neck_01"), EPhysBodyOp::PBO_None);
    }

    if (CharacterAnimClass)
    {
        FirstPersonMeshComponent->SetAnimInstanceClass(CharacterAnimClass);
        GetMesh()->SetAnimInstanceClass(CharacterAnimClass);
    }

    // 가시성 및 그림자
    FirstPersonMeshComponent->SetOnlyOwnerSee(true);
    GetMesh()->SetOwnerNoSee(true);
    GetMesh()->CastShadow = true;
    GetMesh()->bCastHiddenShadow = true;

    // Input Mapping Context 등록
    if (APlayerController* PC = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(FirstPersonContext, 0);
        }
    }
}

// Called every frame
void AFPSCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    const float Target = bIsCrouched ? CrouchViewOffset : 0.0f;
    CurrentCrouchOffset = FMath::FInterpTo(CurrentCrouchOffset, Target, DeltaTime, CrouchInterpSpeed);

    FVector Loc = FirstPersonMeshComponent->GetRelativeLocation();
    Loc.Z = DefaultFirstPersonMeshZ - CurrentCrouchOffset;
    FirstPersonMeshComponent->SetRelativeLocation(Loc);

}

// Called to bind functionality to input
void AFPSCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EIC = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFPSCharacter::Move);
        EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFPSCharacter::Look);
        EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
        EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
        EIC->BindAction(SprintAction, ETriggerEvent::Started, this, &AFPSCharacter::StartSprint);
        EIC->BindAction(SprintAction, ETriggerEvent::Completed, this, &AFPSCharacter::StopSprint);

        EIC->BindAction(CrouchAction, ETriggerEvent::Started, this, &AFPSCharacter::CrouchPressed);
        EIC->BindAction(CrouchAction, ETriggerEvent::Completed, this, &AFPSCharacter::CrouchReleased);
    }
}

void AFPSCharacter::Move(const FInputActionValue& Value)
{
    const FVector2D Input = Value.Get<FVector2D>();
    if (Controller)
    {
        AddMovementInput(GetActorRightVector(), Input.X);
        AddMovementInput(GetActorForwardVector(), Input.Y);
    }
}

void AFPSCharacter::Look(const FInputActionValue& Value)
{
    const FVector2D Input = Value.Get<FVector2D>();
    if (Controller)
    {
        AddControllerYawInput(Input.X);
        AddControllerPitchInput(Input.Y);
    }
}

void AFPSCharacter::StartSprint()
{
    // 앉은 상태에서 달리면 일어나기를 시도
    if (bIsCrouched)
    {
        UnCrouch();
    }
    bIsSprinting = true;
    UpdateMovementSpeed();
}

void AFPSCharacter::StopSprint()
{
    bIsSprinting = false;
    UpdateMovementSpeed();
}

void AFPSCharacter::UpdateMovementSpeed()
{
    GetCharacterMovement()->MaxWalkSpeed = bIsSprinting ? SprintSpeed : WalkSpeed;
}

void AFPSCharacter::CrouchPressed()
{
    if (bToggleCrouch && bIsCrouched)
    {
        UnCrouch();
        return;
    }

    if (bIsSprinting)
    {
        StopSprint();
    }
    Crouch();
}

void AFPSCharacter::CrouchReleased()
{
    if (!bToggleCrouch)
    {
        UnCrouch();
    }
}