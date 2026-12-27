// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "FirstPersonAnimInstance.generated.h"

class AFPSCharacter;
class UCharacterMovementComponent;
/**
 *
 */
UCLASS()
class PROJECTHIRED_API UFirstPersonAnimInstance : public UAnimInstance
{
    GENERATED_BODY()

public:
    virtual void NativeInitializeAnimation() override;
    virtual void NativeUpdateAnimation(float DeltaSeconds) override;            // 게임 스레드
    virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;  // 워커 스레드

protected:
    // ---------- 참조 ----------
    UPROPERTY(BlueprintReadOnly, Category = "References")
    TObjectPtr<AFPSCharacter> Character;

    UPROPERTY(BlueprintReadOnly, Category = "References")
    TObjectPtr<UCharacterMovementComponent> MovementComponent;

    // ---------- AnimGraph에서 사용하는 값 ----------
    UPROPERTY(BlueprintReadOnly, Category = "Locomotion")
    FVector Velocity = FVector::ZeroVector;

    UPROPERTY(BlueprintReadOnly, Category = "Locomotion")
    float GroundSpeed = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Locomotion")
    float Direction = 0.0f;              // -180 ~ 180

    UPROPERTY(BlueprintReadOnly, Category = "Locomotion")
    bool bShouldMove = false;            // Idle <-> Move 전환 조건

    UPROPERTY(BlueprintReadOnly, Category = "Locomotion")
    bool bIsCrouching = false;

    UPROPERTY(BlueprintReadOnly, Category = "Locomotion")
    bool bIsFalling = false;

    UPROPERTY(BlueprintReadOnly, Category = "Locomotion")
    float VerticalVelocity = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Locomotion")
    bool bIsJumping = false;     // 공중 + 상승 중

    // ---------- 튜닝 ----------
    UPROPERTY(EditDefaultsOnly, Category = "Locomotion|Settings")
    float MoveSpeedThreshold = 3.0f;     // 게임패드 미세 입력 무시

private:
    bool TryCacheReferences();

    // 게임 스레드에서 읽은 스냅샷 (워커 스레드에서는 액터에 직접 접근하지 않음)
    FRotator ActorRotation = FRotator::ZeroRotator;
    bool bHasAcceleration = false;
};