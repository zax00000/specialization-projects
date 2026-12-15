#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PBBucket.generated.h"

class UBoxComponent;

UCLASS(Abstract)
class PEBBLE_API APBBucket : public AActor
{
	GENERATED_BODY()

public:
	APBBucket();

	virtual void Tick(float DeltaTime) override;

	// how far it moves to each side of its start position
	UPROPERTY(EditAnywhere, Category = "Bucket")
	double MoveRange = 470.0;

	UPROPERTY(EditAnywhere, Category = "Bucket")
	double MoveSpeed = 250.0;

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleCatch(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere, Category = "Pebble")
	TObjectPtr<UBoxComponent> CatchZone;

	double StartX = 0.0;
	double Direction = 1.0;
};