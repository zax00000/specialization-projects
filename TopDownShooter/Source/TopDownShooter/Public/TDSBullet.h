#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDSBullet.generated.h"

class UProjectileMovementComponent;
class USphereComponent;

UCLASS(Abstract)
class TOPDOWNSHOOTER_API ATDSBullet : public AActor
{
	GENERATED_BODY()

public:
	ATDSBullet();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Bullet")
	float Damage = 25.f;

private:
	UFUNCTION()
	void HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);

	UPROPERTY(VisibleAnywhere, Category = "Bullet")
	TObjectPtr<USphereComponent> Sphere;

	UPROPERTY(VisibleAnywhere, Category = "Bullet")
	TObjectPtr<UProjectileMovementComponent> Movement;
};
