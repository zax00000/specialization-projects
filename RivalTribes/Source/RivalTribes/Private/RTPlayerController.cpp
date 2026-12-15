#include "RTPlayerController.h"

#include "Kismet/KismetSystemLibrary.h"

void ARTPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Tick and not PlayerTick: while the game is paused Unreal only calls Tick here
	if (WasInputKeyJustPressed(EKeys::Escape))
	{
		UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
	}
	if (WasInputKeyJustPressed(EKeys::SpaceBar))
	{
		SetPause(!IsPaused());
	}
}
