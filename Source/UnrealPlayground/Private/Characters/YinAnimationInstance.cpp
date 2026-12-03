// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/YinAnimationInstance.h"
#include "Characters/YinGemes.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"


void UYinAnimationInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	yinGemes = Cast<AYinGemes>(TryGetPawnOwner());
	if (yinGemes)
	{
		yinGemesMovement = yinGemes->GetCharacterMovement();
	}
}

void UYinAnimationInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (yinGemesMovement)
	{
		GroundSpeed = UKismetMathLibrary::VSizeXY(yinGemesMovement->Velocity);
		isFalling = yinGemesMovement->IsFalling();

	}
}
