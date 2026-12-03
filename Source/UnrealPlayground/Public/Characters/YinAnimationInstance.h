// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "YinAnimationInstance.generated.h"

/**
 * 
 */
class AYinGemes;

UCLASS()
class UNREALPLAYGROUND_API UYinAnimationInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(BlueprintReadOnly)
	AYinGemes* yinGemes;

	UPROPERTY(BlueprintReadOnly, Category = Movement)
	class UCharacterMovementComponent* yinGemesMovement;

	UPROPERTY(BlueprintReadOnly, Category = Movement)
	float GroundSpeed;

	UPROPERTY(BlueprintReadOnly, Category = Movement)
	bool isFalling;
	
};
