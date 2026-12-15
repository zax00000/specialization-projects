#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDSPickup.generated.h"

class ATDSHero;
class USphereComponent;

// placed in the level, the hero collects it by walking over it
UCLASS(Abstract)
class TOPDOWNSHOOTER_API ATDSPickup : public AActor
{
	GENERATED_BODY()

public:
	ATDSPickup();

protected:
	virtual void BeginPlay() override;

	// returns true when the hero took it, false leaves it in the level
	virtual bool GiveTo(ATDSHero* Hero) { return false; }

private:
	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere, Category = "Pickup")
	TObjectPtr<USphereComponent> Sphere;
};
