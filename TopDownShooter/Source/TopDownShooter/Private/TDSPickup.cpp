#include "TDSPickup.h"
#include "TDSHero.h"

#include "Components/SphereComponent.h"

ATDSPickup::ATDSPickup()
{
	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	RootComponent = Sphere;
	Sphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
}

void ATDSPickup::BeginPlay()
{
	Super::BeginPlay();
	Sphere->OnComponentBeginOverlap.AddDynamic(this, &ATDSPickup::HandleOverlap);
}

void ATDSPickup::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ATDSHero* Hero = Cast<ATDSHero>(OtherActor);
	if (!Hero)
	{
		return;
	}

	if (GiveTo(Hero))
	{
		Destroy();
	}
}
