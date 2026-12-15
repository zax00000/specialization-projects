#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ISCameraPawn.generated.h"

class UCameraComponent;
class USpringArmComponent;

// the player: a point on the island with a camera on an arm looking down at it.
// The arm's angle and the camera are set in BP_CameraPawn.
UCLASS(Abstract)
class ISLANDSHAPER_API AISCameraPawn : public APawn
{
	GENERATED_BODY()

public:
	AISCameraPawn();

	// X forward, Y right, seen from the camera
	void Move(const FVector2D& Direction, float DeltaTime);
	void Turn(float Direction, float DeltaTime);
	// positive comes closer
	void Zoom(float Steps);

protected:
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USpringArmComponent> Arm;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> Camera;

	// cm per second when the arm is 5000 cm long, faster when it is longer
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float MoveSpeed = 3000.f;

	// degrees per second
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float TurnSpeed = 90.f;

	// arm length change for one step of the mouse wheel
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float ZoomStep = 600.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float MinZoom = 1500.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float MaxZoom = 16000.f;

	// the camera can't move further from the middle of the island than this
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float MaxDistance = 8000.f;
};
