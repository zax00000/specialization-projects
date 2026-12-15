#include "TBGPlayerController.h"
#include "TBGGameMode.h"
#include "TBGTile.h"
#include "TBGUnit.h"

#include "Engine/HitResult.h"
#include "Engine/World.h"
#include "Kismet/KismetSystemLibrary.h"

ATBGPlayerController::ATBGPlayerController()
{
	bShowMouseCursor = true;
}

void ATBGPlayerController::BeginPlay()
{
	Super::BeginPlay();

	FInputModeGameAndUI Mode;
	Mode.SetHideCursorDuringCapture(false);
	SetInputMode(Mode);
}

void ATBGPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	if (WasInputKeyJustPressed(EKeys::Escape))
	{
		UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
	}

	ATBGGameMode* GameMode = GetWorld()->GetAuthGameMode<ATBGGameMode>();
	if (WasInputKeyJustPressed(EKeys::Enter))
	{
		GameMode->Restart();
	}
	if (GameMode->IsGameOver() || GameMode->IsAITurn())
	{
		return;
	}

	if (WasInputKeyJustPressed(EKeys::LeftMouseButton))
	{
		SelectUnit(GameMode);
	}
	if (WasInputKeyJustPressed(EKeys::RightMouseButton))
	{
		UseSelectedUnit(GameMode);
	}
	if (WasInputKeyJustPressed(EKeys::SpaceBar))
	{
		GameMode->EndTurn();
		SelectedUnit = nullptr;
		GameMode->ShowOptions(nullptr);
	}
}

ATBGTile* ATBGPlayerController::GetTileUnderMouse() const
{
	FHitResult Hit;
	GetHitResultUnderCursor(ECC_Visibility, false, Hit);

	// a click on a unit counts as a click on the tile it stands on
	ATBGUnit* Unit = Cast<ATBGUnit>(Hit.GetActor());
	if (Unit)
	{
		return Unit->GetTile();
	}
	return Cast<ATBGTile>(Hit.GetActor());
}

void ATBGPlayerController::SelectUnit(ATBGGameMode* GameMode)
{
	SelectedUnit = nullptr;

	ATBGTile* Tile = GetTileUnderMouse();
	if (Tile)
	{
		ATBGUnit* Unit = GameMode->GetUnitOnTile(Tile);
		if (Unit && Unit->GetTeam() == GameMode->GetCurrentTeam())
		{
			SelectedUnit = Unit;
		}
	}
	GameMode->ShowOptions(SelectedUnit);
}

void ATBGPlayerController::UseSelectedUnit(ATBGGameMode* GameMode)
{
	ATBGTile* Tile = GetTileUnderMouse();
	if (!SelectedUnit || !Tile)
	{
		return;
	}

	// the color of the tile already says what is allowed there
	if (Tile->GetState() == ETBGTileState::Move)
	{
		SelectedUnit->MoveToTile(Tile);
	}
	else if (Tile->GetState() == ETBGTileState::Attack)
	{
		SelectedUnit->Attack(GameMode->GetUnitOnTile(Tile));
	}
	GameMode->ShowOptions(SelectedUnit);
}
