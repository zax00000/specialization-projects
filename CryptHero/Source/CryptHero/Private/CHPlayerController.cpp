#include "CHPlayerController.h"
#include "CHHero.h"
#include "CHInventoryComponent.h"

#include "Blueprint/UserWidget.h"
#include "Kismet/KismetSystemLibrary.h"

ACHPlayerController::ACHPlayerController()
{
	bShowMouseCursor = true;
	SkillKeys.Add(EKeys::Q);
	SkillKeys.Add(EKeys::E);
	BeltKeys.Add(EKeys::One);
	BeltKeys.Add(EKeys::Two);
	BeltKeys.Add(EKeys::Three);
	BeltKeys.Add(EKeys::Four);
}

void ACHPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// the mouse is for the game and for the buttons of the HUD
	FInputModeGameAndUI Mode;
	Mode.SetHideCursorDuringCapture(false);
	SetInputMode(Mode);

	if (HudClass)
	{
		CreateWidget<UUserWidget>(this, HudClass)->AddToViewport();
	}
}

void ACHPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	if (WasInputKeyJustPressed(EKeys::Escape))
	{
		UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
	}

	ACHHero* Hero = Cast<ACHHero>(GetPawn());
	if (!Hero)
	{
		return;
	}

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

	// the hero turns with the controller's rotation, so it always faces the mouse
	UpdateMousePoint(Hero->GetActorLocation());
	FVector ToMouse = MousePoint - Hero->GetActorLocation();
	ToMouse.Z = 0.f;
	if (!ToMouse.IsNearlyZero())
	{
		SetControlRotation(ToMouse.Rotation());
	}

	// a click on the HUD doesn't get here, so clicking items doesn't attack
	if (IsInputKeyDown(EKeys::LeftMouseButton))
	{
		Hero->Attack();
	}
	// the buttons of the HUD only use the left button, so a right click gets here everywhere
	if (WasInputKeyJustPressed(EKeys::RightMouseButton))
	{
		Hero->GetInventory()->DropHandItem();
	}
	for (int32 Index = 0; Index < SkillKeys.Num(); Index++)
	{
		if (WasInputKeyJustPressed(SkillKeys[Index]))
		{
			Hero->CastSkill(Index);
		}
	}
	for (int32 Index = 0; Index < BeltKeys.Num(); Index++)
	{
		if (WasInputKeyJustPressed(BeltKeys[Index]))
		{
			Hero->GetInventory()->UsePotion(Index);
		}
	}
}

void ACHPlayerController::UpdateMousePoint(const FVector& HeroLocation)
{
	FVector MouseLocation;
	FVector MouseDirection;
	if (DeprojectMousePositionToWorld(MouseLocation, MouseDirection))
	{
		// where the mouse ray meets a flat plane at the height of the hero
		const FPlane HeroPlane(HeroLocation, FVector::UpVector);
		MousePoint = FMath::RayPlaneIntersection(MouseLocation, MouseDirection, HeroPlane);
	}
}
