#include "ISPlayerController.h"
#include "ISCameraPawn.h"
#include "ISRailway.h"
#include "ISTerrain.h"

#include "Blueprint/UserWidget.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

AISPlayerController::AISPlayerController()
{
	bShowMouseCursor = true;
}

void AISPlayerController::BeginPlay()
{
	Super::BeginPlay();

	FInputModeGameAndUI Mode;
	Mode.SetHideCursorDuringCapture(false);
	SetInputMode(Mode);

	// the level has one terrain and one railway
	Terrain = Cast<AISTerrain>(UGameplayStatics::GetActorOfClass(this, AISTerrain::StaticClass()));
	Railway = Cast<AISRailway>(UGameplayStatics::GetActorOfClass(this, AISRailway::StaticClass()));
	if (BrushClass)
	{
		Brush = GetWorld()->SpawnActor<AActor>(BrushClass);
	}
	if (HudClass)
	{
		CreateWidget<UUserWidget>(this, HudClass)->AddToViewport();
	}
}

void AISPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	if (WasInputKeyJustPressed(EKeys::Escape))
	{
		UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
	}
	if (!Terrain || !Railway)
	{
		return;
	}

	ReadSettingKeys();
	MoveCamera(DeltaTime);
	UseTool();
}

int32 AISPlayerController::GetSeed() const
{
	if (Terrain)
	{
		return Terrain->GetSeed();
	}
	return 0;
}

void AISPlayerController::ReadSettingKeys()
{
	if (WasInputKeyJustPressed(EKeys::One))
	{
		Tool = EISTool::Corner;
	}
	if (WasInputKeyJustPressed(EKeys::Two))
	{
		Tool = EISTool::Tile;
	}
	if (WasInputKeyJustPressed(EKeys::Three))
	{
		Tool = EISTool::Station;
	}
	if (WasInputKeyJustPressed(EKeys::R))
	{
		Terrain->Generate(FMath::Rand());
		Railway->RemoveAllStations();
	}
}

void AISPlayerController::MoveCamera(float DeltaTime)
{
	AISCameraPawn* CameraPawn = Cast<AISCameraPawn>(GetPawn());
	if (!CameraPawn)
	{
		return;
	}

	FVector2D Direction = FVector2D::ZeroVector;
	if (IsInputKeyDown(EKeys::W))
	{
		Direction.X += 1.f;
	}
	if (IsInputKeyDown(EKeys::S))
	{
		Direction.X -= 1.f;
	}
	if (IsInputKeyDown(EKeys::D))
	{
		Direction.Y += 1.f;
	}
	if (IsInputKeyDown(EKeys::A))
	{
		Direction.Y -= 1.f;
	}
	CameraPawn->Move(Direction.GetSafeNormal(), DeltaTime);

	if (IsInputKeyDown(EKeys::Q))
	{
		CameraPawn->Turn(-1.f, DeltaTime);
	}
	if (IsInputKeyDown(EKeys::E))
	{
		CameraPawn->Turn(1.f, DeltaTime);
	}
	if (WasInputKeyJustPressed(EKeys::MouseScrollUp))
	{
		CameraPawn->Zoom(1.f);
	}
	if (WasInputKeyJustPressed(EKeys::MouseScrollDown))
	{
		CameraPawn->Zoom(-1.f);
	}
}

void AISPlayerController::UseTool()
{
	// the terrain has collision, so the mouse finds it with a normal trace
	FHitResult Hit;
	GetHitResultUnderCursor(ECC_Visibility, false, Hit);
	if (Hit.GetActor() != Terrain)
	{
		if (Brush)
		{
			Brush->SetActorHiddenInGame(true);
		}
		return;
	}

	// one click is one step
	int32 Change = 0;
	if (WasInputKeyJustPressed(EKeys::LeftMouseButton))
	{
		Change = 1;
	}
	if (WasInputKeyJustPressed(EKeys::RightMouseButton))
	{
		Change = -1;
	}

	if (Tool == EISTool::Corner)
	{
		const FIntPoint Corner = Terrain->GetCornerAt(Hit.Location);
		ShowBrush(Terrain->GetCornerLocation(Corner), Terrain->GetTileSize() * 0.3f);
		if (Change != 0)
		{
			Terrain->ChangeCorner(Corner, Change);
			Railway->Rebuild();
		}
	}
	else
	{
		const FIntPoint Tile = Terrain->GetTileAt(Hit.Location);
		ShowBrush(Terrain->GetTileCenter(Tile), Terrain->GetTileSize() * 0.75f);
		if (Tool == EISTool::Tile && Change != 0)
		{
			Terrain->ChangeTile(Tile, Change);
			Railway->Rebuild();
		}
		// the station tool builds with the left button and removes with the right one
		if (Tool == EISTool::Station && Change > 0)
		{
			Railway->AddStation(Tile);
		}
		if (Tool == EISTool::Station && Change < 0)
		{
			Railway->RemoveStation(Tile);
		}
	}
}

void AISPlayerController::ShowBrush(const FVector& Location, float Radius)
{
	if (!Brush)
	{
		return;
	}

	// the decal in BP_Brush is turned to shine down, a child is scaled along its own axes,
	// so its Y and Z are the ring's width and X is how deep it reaches
	Brush->SetActorHiddenInGame(false);
	Brush->SetActorLocation(Location);
	Brush->SetActorScale3D(FVector(1.f, Radius / 50.f, Radius / 50.f));
}
