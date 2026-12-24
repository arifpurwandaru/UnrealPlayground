
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MbahneItem.generated.h"

class USphereComponent;

enum class EItemState : uint8 {
	EIS_Hovering,
	EIS_Equipped
};

UCLASS()
class UNREALPLAYGROUND_API AMbahneItem : public AActor
{
	GENERATED_BODY()
	
public:	
	AMbahneItem();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sine Parameters")
	float Amplitude = 0.25f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sine Parameters")
	float TimeConstant = 5.f;

	UFUNCTION(BlueprintPure)
	float TransformedSin();

	UFUNCTION(BlueprintPure)
	float TransformedCos();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* itemMesh;

	EItemState itemState = EItemState::EIS_Hovering;

	UFUNCTION()
	virtual void PasMulaiOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	virtual void PasAkhirOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	float RunningTime;

	UPROPERTY(VisibleAnywhere)
	USphereComponent* sphere;
};
