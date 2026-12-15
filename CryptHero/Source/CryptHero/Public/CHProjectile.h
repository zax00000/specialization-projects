#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CHProjectile.generated.h"

class UProjectileMovementComponent;
class USphereComponent;

// a projectile of a skill (BP_Firebolt), the skill sets its damage when it is cast
UCLASS(Abstract)
class CRYPTHERO_API ACHProjectile : public AActor
{
	GENERATED_BODY()

public:
	ACHProjectile();

	void SetDamage(float NewDamage) { Damage = NewDamage; }

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);

	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	TObjectPtr<USphereComponent> Sphere;

	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	TObjectPtr<UProjectileMovementComponent> Movement;

	float Damage = 0.f;
};
