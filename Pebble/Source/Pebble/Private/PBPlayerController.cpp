#include "PBPlayerController.h"
#include "PBGameMode.h"
#include "PBLauncher.h"

#include "Engine/World.h"
#include "Kismet/KismetSystemLibrary.h"

APBPlayerController::APBPlayerController()
{
	bShowMouseCursor = true;
}

void APBPlayerController::BeginPlay()
{
	Super::BeginPlay();

	FInputModeGameAndUI Mode;
	Mode.SetHideCursorDuringCapture(false);
	SetInputMode(Mode);
}

void APBPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	APBGameMode* GameMode = GetWorld()->GetAuthGameMode<APBGameMode>();
	if (!GameMode)
	{
		return;
	}

	if (WasInputKeyJustPressed(EKeys::Escape))
	{
		UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
	}
	APBLauncher* Launcher = GameMode->GetLauncher();
	if (Launcher)
	{
		Aim(Launcher, DeltaTime);
	}
	if (WasInputKeyJustPressed(EKeys::LeftMouseButton) || WasInputKeyJustPressed(EKeys::SpaceBar))
	{
		GameMode->Fire();
	}
	if (WasInputKeyJustPressed(EKeys::Enter))
	{
		GameMode->Continue();
	}
	if (WasInputKeyJustPressed(EKeys::One))
	{
		GameMode->OpenLevel(0);
	}
	if (WasInputKeyJustPressed(EKeys::Two))
	{
		GameMode->OpenLevel(1);
	}
}

void APBPlayerController::Aim(APBLauncher* Launcher, float DeltaTime)
{
	double KeyDirection = 0.0;
	if (IsInputKeyDown(EKeys::Right) || IsInputKeyDown(EKeys::D))
	{
		KeyDirection += 1.0;
	}
	if (IsInputKeyDown(EKeys::Left) || IsInputKeyDown(EKeys::A))
	{
		KeyDirection -= 1.0;
	}
	if (KeyDirection != 0.0)
	{
		Launcher->RotateAim(KeyDirection * Launcher->KeyboardAimSpeed * DeltaTime);
		return;
	}

	// mouse only when it moved, so it doesn't fight the keys
	float MouseX = 0.f;
	float MouseY = 0.f;
	if (!GetMousePosition(MouseX, MouseY))
	{
		return;
	}
	const FVector2D MousePosition(MouseX, MouseY);
	if (MousePosition == LastMousePosition)
	{
		return;
	}
	LastMousePosition = MousePosition;

	// orthographic camera facing the board, so X and Z under the mouse are already on the board
	FVector WorldLocation;
	FVector WorldDirection;
	if (DeprojectScreenPositionToWorld(MouseX, MouseY, WorldLocation, WorldDirection))
	{
		Launcher->AimAt(WorldLocation);
	}
}