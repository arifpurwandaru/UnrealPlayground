#pragma once


UENUM(BlueprintType)
enum class ECharacterState : uint8 {
	ECS_Unequipped UMETA(DisplayName = "Unequipped"),
	EquippedOneHandedWeapon UMETA(DisplayName = "Equipped One-Handed Weapon"),
	EquippedTwoHandedWeapon UMETA(DisplayName = "Equipped Two-Handed Weapon")
};
