// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/FirstPersonAnimInstance.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/FPSCharacter.h"
#include "KismetAnimationLibrary.h"

void UFirstPersonAnimInstance::NativeInitializeAnimation()
{
    Super::NativeInitializeAnimation();
    TryCacheReferences();
}

bool UFirstPersonAnimInstance::TryCacheReferences()
{
    if (Character && MovementComponent)
    {
        return true;
    }

    Character = Cast<AFPSCharacter>(TryGetPawnOwner());
    MovementComponent = Character ? Character->GetCharacterMovement() : nullptr;
    return Character && MovementComponent;
}

void UFirstPersonAnimInstance::NativeUpdateAnimation(float DeltaSeconds)// 게임 스레드
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    if (!TryCacheReferences())   // 에디터 프리뷰나 Possess 이전에는 Owner가 없을 수 있음
    {
        return;
    }

    Velocity = Character->GetVelocity();
    ActorRotation = Character->GetActorRotation();
    bIsCrouching = Character->bIsCrouched;
    bIsFalling = MovementComponent->IsFalling();

    // 가속도는 다른 클라이언트(Simulated Proxy)에 복제되지 않으므로 속도만으로 판단
    if (Character->GetLocalRole() == ROLE_SimulatedProxy)
    {
        bHasAcceleration = true;
    }
    else
    {
        bHasAcceleration = !MovementComponent->GetCurrentAcceleration().IsNearlyZero();
    }
}

// 게임 스레드: 액터/컴포넌트에서 데이터만 읽어 둔다
void UFirstPersonAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{

    Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);

    GroundSpeed = Velocity.Size2D();

    // 입력을 떼는 즉시 Idle로 전환되도록 가속도도 함께 확인
    bShouldMove = (GroundSpeed > MoveSpeedThreshold) && bHasAcceleration;

    // 멈출 때 방향이 0으로 튀지 않도록 이동 중일 때만 갱신
    if (GroundSpeed > MoveSpeedThreshold)
    {
        Direction = UKismetAnimationLibrary::CalculateDirection(Velocity, ActorRotation);
        VerticalVelocity = Velocity.Z;
        bIsJumping = bIsFalling && (VerticalVelocity > 0.0f);
    }
}