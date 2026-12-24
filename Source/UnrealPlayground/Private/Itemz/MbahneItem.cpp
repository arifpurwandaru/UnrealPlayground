
#include "Itemz/MbahneItem.h"
#include "Components/SphereComponent.h"
#include "Characters/IbrilChar.h"

AMbahneItem::AMbahneItem()
{
	PrimaryActorTick.bCanEverTick = true;
	
	itemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMeshComponent"));
	SetRootComponent(itemMesh);

	sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	sphere->SetupAttachment(GetRootComponent());

}

void AMbahneItem::BeginPlay()
{
	Super::BeginPlay();

	sphere->OnComponentBeginOverlap.AddDynamic(this, &AMbahneItem::PasMulaiOverlap);
	sphere->OnComponentEndOverlap.AddDynamic(this, &AMbahneItem::PasAkhirOverlap);
	
}

float AMbahneItem::TransformedSin()
{
	return Amplitude * FMath::Sin(RunningTime * TimeConstant);
}

float AMbahneItem::TransformedCos()
{
	return Amplitude * FMath::Cos(RunningTime * TimeConstant);
}

void AMbahneItem::PasMulaiOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AIbrilChar* ibrilChar = Cast<AIbrilChar>(OtherActor);
	if (ibrilChar) {
		ibrilChar->SetOverlappingItem(this);
	}
}

void AMbahneItem::PasAkhirOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	AIbrilChar* ibrilChar = Cast<AIbrilChar>(OtherActor);
	if (ibrilChar) {
		ibrilChar->SetOverlappingItem(nullptr);
	}
}

void AMbahneItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	RunningTime += DeltaTime;

	if (itemState == EItemState::EIS_Hovering) {
		AddActorWorldOffset(FVector(0.f, 0.f, TransformedSin()));
	}

}

