#include "ISCameraPawn.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

AISCameraPawn::AISCameraPawn()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Arm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Arm"));
	Arm->SetupAttachment(Root);
	// the arm keeps its length, even when a hill is between the camera and the pawn
	Arm->bDoCollisionTest = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(Arm);
}

void AISCameraPawn::Move(const FVector2D& Direction, float DeltaTime)
{
	// along the ground in the direction the camera looks, faster when it is far away
	const FRotator Yaw(0.f, GetActorRotation().Yaw, 0.f);
	const FVector Offset = Yaw.RotateVector(FVector(Direction.X, Direction.Y, 0.f)) * MoveSpeed * Arm->TargetArmLength / 5000.f * DeltaTime;
	FVector Location = GetActorLocation() + Offset;
	Location.X = FMath::Clamp(Location.X, -MaxDistance, MaxDistance);
	Location.Y = FMath::Clamp(Location.Y, -MaxDistance, MaxDistance);
	SetActorLocation(Location);
}

void AISCameraPawn::Turn(float Direction, float DeltaTime)
{
	AddActorWorldRotation(FRotator(0.f, Direction * TurnSpeed * DeltaTime, 0.f));
}

void AISCameraPawn::Zoom(float Steps)
{
	Arm->TargetArmLength = FMath::Clamp(Arm->TargetArmLength - Steps * ZoomStep, MinZoom, MaxZoom);
}
