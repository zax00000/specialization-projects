#include "TDSPlayerController.h"
#include "TDSGameMode.h"
#include "TDSHero.h"

#include "Engine/World.h"
#include "Kismet/KismetSystemLibrary.h"

ATDSPlayerController::ATDSPlayerController()
{
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Crosshairs;
}

void ATDSPlayerController::BeginPlay()
{
	Super::BeginPlay();

	FInputModeGameAndUI Mode;
	Mode.SetHideCursorDuringCapture(false);
	SetInputMode(Mode);
}

void ATDSPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	if (WasInputKeyJustPressed(EKeys::Escape))
	{
		UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
	}
	if (WasInputKeyJustPressed(EKeys::Enter))
	{
		GetWorld()->GetAuthGameMode<ATDSGameMode>()->Restart();
	}

	ATDSHero* Hero = Cast<ATDSHero>(GetPawn());
	if (!Hero || Hero->IsDead())
	{
		return;
	}

	Move(Hero);
	Aim(Hero);
	if (IsInputKeyDown(EKeys::LeftMouseButton))
	{
		Hero->Shoot();
	}
}

void ATDSPlayerController::Move(ATDSHero* Hero)
{
	// the camera never turns, so up on the screen is always +X and right is +Y
	if (IsInputKeyDown(EKeys::W))
	{
		Hero->AddMovementInput(FVector::ForwardVector);
	}
	if (IsInputKeyDown(EKeys::S))
	{
		Hero->AddMovementInput(-FVector::ForwardVector);
	}
	if (IsInputKeyDown(EKeys::D))
	{
		Hero->AddMovementInput(FVector::RightVector);
	}
	if (IsInputKeyDown(EKeys::A))
	{
		Hero->AddMovementInput(-FVector::RightVector);
	}
}

void ATDSPlayerController::Aim(ATDSHero* Hero)
{
	FVector MouseLocation;
	FVector MouseDirection;
	if (!DeprojectMousePositionToWorld(MouseLocation, MouseDirection))
	{
		return;
	}

	// perspective camera: the point under the mouse is where the mouse ray meets a plane at the height of the gun
	const FPlane GunPlane(Hero->GetMuzzleLocation(), FVector::UpVector);
	const FVector AimPoint = FMath::RayPlaneIntersection(MouseLocation, MouseDirection, GunPlane);

	FVector ToAimPoint = AimPoint - Hero->GetActorLocation();
	ToAimPoint.Z = 0.0;
	// the hero turns with the controller's rotation
	SetControlRotation(ToAimPoint.Rotation());
}
