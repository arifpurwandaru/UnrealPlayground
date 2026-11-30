// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "YinGemes.generated.h"


class UInputMappingContext;
class UInputAction;
class USpringArmComponent;
class UCameraComponent;

UCLASS()
class UNREALPLAYGROUND_API AYinGemes : public ACharacter
{
	GENERATED_BODY()

public:
	AYinGemes();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = Input)
	UInputMappingContext* yinIMC;

	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* yinMoveAction;

	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* yinLookAction;

	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* yinJumpAction;

	void Move(const FInputActionValue& value);
	void Look(const FInputActionValue& value);
	void Jump();

private:
	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* springArm;
	UPROPERTY(VisibleAnywhere)
	UCameraComponent* camera;

};
