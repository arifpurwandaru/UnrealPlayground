// Fill out your copyright notice in the Description page of Project Settings.


#include "Itemz/Weapons/MyBasicWeapon.h"
#include "Characters/IbrilChar.h"


void AMyBasicWeapon::Equip(USceneComponent* InParent, FName InSocketName)
{
	FAttachmentTransformRules transformRules(EAttachmentRule::SnapToTarget, true);
	itemMesh->AttachToComponent(InParent, transformRules, InSocketName);
	itemState = EItemState::EIS_Equipped;
}

void AMyBasicWeapon::PasMulaiOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::PasMulaiOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
}

void AMyBasicWeapon::PasAkhirOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	Super::PasAkhirOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex);

}
