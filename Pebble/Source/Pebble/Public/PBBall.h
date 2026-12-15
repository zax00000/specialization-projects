#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PBBall.generated.h"

class UStaticMeshComponent;

UCLASS(Abstract)
class PEBBLE_API APBBall : public AActor
{
	GENERATED_BODY()

public:
	APBBall();

	virtual void Tick(float DeltaTime) override;

	void Launch(const FVector& Velocity);
	void WakeUp();

	float GetStuckTime() const { return StuckTime; }

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);

	UPROPERTY(VisibleAnywhere, Category = "Pebble")
	TObjectPtr<UStaticMeshComponent> Mesh;

	float StuckTime = 0.f;
};