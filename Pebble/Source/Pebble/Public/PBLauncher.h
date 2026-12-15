#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PBLauncher.generated.h"

class UInstancedStaticMeshComponent;

UCLASS(Abstract)
class PEBBLE_API APBLauncher : public AActor
{
	GENERATED_BODY()

public:
	APBLauncher();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category = "Launcher")
	double LaunchSpeed = 950.0;

	// degrees from straight down
	UPROPERTY(EditAnywhere, Category = "Launcher")
	double MaxAimAngle = 85.0;

	// degrees per second
	UPROPERTY(EditAnywhere, Category = "Launcher")
	double KeyboardAimSpeed = 60.0;

	// same size as the ball in BP_Ball
	UPROPERTY(EditAnywhere, Category = "Launcher")
	double BallRadius = 12.0;

	UPROPERTY(EditAnywhere, Category = "Launcher")
	double AimDotScale = 0.13;

	void AimAt(const FVector& Point);
	void RotateAim(double DeltaDegrees);

	FVector GetMuzzleLocation() const;
	FVector GetLaunchVelocity() const;

	void SetLoaded(bool bInLoaded);

private:
	void SetAimAngle(double Degrees);
	void UpdateAimGuide();

	UPROPERTY(VisibleAnywhere, Category = "Pebble")
	TObjectPtr<USceneComponent> Pivot;

	UPROPERTY(VisibleAnywhere, Category = "Pebble")
	TObjectPtr<USceneComponent> Muzzle;

	UPROPERTY(VisibleAnywhere, Category = "Pebble")
	TObjectPtr<UInstancedStaticMeshComponent> GuideDots;

	// 0 = straight down, positive = to the right
	double AimAngle = 0.0;
	bool bLoaded = false;
};