// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/YinGemes.h"
#include "Components/InputComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

AYinGemes::AYinGemes()
{
	PrimaryActorTick.bCanEverTick = true;
	// tiga line below is to prevent the character from rotating when moving the camera
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	springArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	springArm->SetupAttachment(GetRootComponent());
	springArm->bUsePawnControlRotation = true;
	springArm->TargetArmLength = 300.f;

	camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	camera->SetupAttachment(springArm);

	// this line below is to make the character rotate when moving
	GetCharacterMovement()->bOrientRotationToMovement = true;

}

void AYinGemes::BeginPlay()
{
	Super::BeginPlay();
	if (APlayerController* playerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(playerController->GetLocalPlayer()))
		{
			subsystem->AddMappingContext(yinIMC, 0);
		}
	}
	
}

void AYinGemes::Move(const FInputActionValue& value)
{
	const FVector2D movementVector = value.Get<FVector2D>();

	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);

	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(Forward, movementVector.Y);
	AddMovementInput(Right, movementVector.X);
}

void AYinGemes::Look(const FInputActionValue& value)
{
	const FVector2D lookVector = value.Get<FVector2D>();

	AddControllerPitchInput(lookVector.Y);
	AddControllerYawInput(lookVector.X);
}

void AYinGemes::Jump()
{
	ACharacter::Jump();
}

void AYinGemes::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AYinGemes::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* enhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		enhancedInputComponent->BindAction(yinMoveAction, ETriggerEvent::Triggered, this, &AYinGemes::Move);
		enhancedInputComponent->BindAction(yinLookAction, ETriggerEvent::Triggered, this, &AYinGemes::Look);
		enhancedInputComponent->BindAction(yinJumpAction, ETriggerEvent::Triggered, this, &AYinGemes::Jump);
	}

}

