#include "Characters/IbrilChar.h"
#include "Components/InputComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GroomComponent.h"
#include "Itemz/MbahneItem.h"
#include "Itemz/Weapons/MyBasicWeapon.h"
#include "Animation/AnimMontage.h"

AIbrilChar::AIbrilChar()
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

	// hair and eyebrows
	hair = CreateDefaultSubobject<UGroomComponent>(TEXT("Hair"));
	hair->SetupAttachment(GetMesh());
	hair->AttachmentName = FString("head");

	eyebrows = CreateDefaultSubobject<UGroomComponent>(TEXT("Eyebrows"));
	eyebrows->SetupAttachment(GetMesh());
	eyebrows->AttachmentName = FString("head");
}

void AIbrilChar::BeginPlay()
{
	Super::BeginPlay();
	if (APlayerController* playerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(playerController->GetLocalPlayer()))
		{
			subsystem->AddMappingContext(ibrilIMC, 0);
		}
	}

	
}

void AIbrilChar::Move(const FInputActionValue& value)
{
	if (actionState == EActionState::EAS_Attacking) {
		return;
	}
	const FVector2D movementVector = value.Get<FVector2D>();
	
	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);

	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(Forward, movementVector.Y);
	AddMovementInput(Right, movementVector.X);
}

void AIbrilChar::Look(const FInputActionValue& value)
{
	const FVector2D lookVector = value.Get<FVector2D>();

	AddControllerPitchInput(lookVector.Y);
	AddControllerYawInput(lookVector.X);
}

void AIbrilChar::Jump()
{
	ACharacter::Jump();
}

void AIbrilChar::EKeyPressed()
{
	AMyBasicWeapon* overlappingWeapon = Cast<AMyBasicWeapon>(overlappingItem);
	if (overlappingWeapon) {
		overlappingWeapon->Equip(GetMesh(), FName("SoketTgKanan"));
		characterState = ECharacterState::EquippedOneHandedWeapon;
	}
}

void AIbrilChar::NormalAttackAction()
{
	if(actionState == EActionState::EAS_Unoccupied && characterState != ECharacterState::ECS_Unequipped) {
		PlayAttackMontage();
		actionState = EActionState::EAS_Attacking;
	}
}

void AIbrilChar::PlayAttackMontage()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && attackMontage) {
		AnimInstance->Montage_Play(attackMontage);
		const int32 selection = FMath::RandRange(0, 1);
		FName sectionName = FName();

		switch (selection) {
		case 0:
			sectionName = FName("Attack1");
			break;
		case 1:
			sectionName = FName("Attack2");
			break;
		default:
			break;
		}
		AnimInstance->Montage_JumpToSection(sectionName, attackMontage);
	}
}

void AIbrilChar::AttackEnd()
{
	actionState = EActionState::EAS_Unoccupied;
}

void AIbrilChar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AIbrilChar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* enhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		enhancedInputComponent->BindAction(ibrilMovement, ETriggerEvent::Triggered, this, &AIbrilChar::Move);
		enhancedInputComponent->BindAction(ibrilLook, ETriggerEvent::Triggered, this, &AIbrilChar::Look);
		enhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &AIbrilChar::Jump);
		enhancedInputComponent->BindAction(equipAction, ETriggerEvent::Triggered, this, &AIbrilChar::EKeyPressed);
		enhancedInputComponent->BindAction(normalAttack, ETriggerEvent::Triggered, this, &AIbrilChar::NormalAttackAction);
	}
}

