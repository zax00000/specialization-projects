#include "TBGGameMode.h"
#include "TBGTile.h"
#include "TBGUnit.h"

#include "Kismet/GameplayStatics.h"

ATBGGameMode::ATBGGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ATBGGameMode::BeginPlay()
{
	Super::BeginPlay();

	TArray<AActor*> FoundTiles;
	UGameplayStatics::GetAllActorsOfClass(this, ATBGTile::StaticClass(), FoundTiles);
	for (AActor* Actor : FoundTiles)
	{
		Tiles.Add(Cast<ATBGTile>(Actor));
	}

	TArray<AActor*> FoundUnits;
	UGameplayStatics::GetAllActorsOfClass(this, ATBGUnit::StaticClass(), FoundUnits);
	for (AActor* Actor : FoundUnits)
	{
		ATBGUnit* Unit = Cast<ATBGUnit>(Actor);
		Units.Add(Unit);
		Unit->PlaceOnTile(GetTileAt(GetGridPosition(Unit)));
	}
}

void ATBGGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!IsAITurn())
	{
		return;
	}

	// one unit at a time with a pause, so the player can see what happens
	AITimer -= DeltaSeconds;
	if (AITimer > 0.f)
	{
		return;
	}
	AITimer = AIDelay;

	ATBGUnit* Unit = FindUnitWithActions();
	if (Unit)
	{
		PlayAIUnit(Unit);
	}
	else
	{
		EndTurn();
		ShowOptions(nullptr);
	}
}

void ATBGGameMode::EndTurn()
{
	if (CurrentTeam == ETBGTeam::Blue)
	{
		CurrentTeam = ETBGTeam::Red;
	}
	else
	{
		CurrentTeam = ETBGTeam::Blue;
		Round++;
	}

	for (ATBGUnit* Unit : Units)
	{
		Unit->ResetActions();
	}
	AITimer = AIDelay;
}

void ATBGGameMode::OnUnitKilled(ATBGUnit* Unit)
{
	Units.Remove(Unit);

	// units only die in the turn of the other team, so that team has won
	if (CountUnits(Unit->GetTeam()) == 0)
	{
		bGameOver = true;
		Winner = CurrentTeam;
		ShowOptions(nullptr);
	}
}

void ATBGGameMode::Restart()
{
	if (bGameOver)
	{
		const FString LevelName = UGameplayStatics::GetCurrentLevelName(this);
		UGameplayStatics::OpenLevel(this, FName(*LevelName));
	}
}

void ATBGGameMode::ShowOptions(const ATBGUnit* Unit)
{
	for (ATBGTile* Tile : Tiles)
	{
		Tile->SetState(ETBGTileState::Normal);
	}
	if (!Unit || bGameOver)
	{
		return;
	}

	Unit->GetTile()->SetState(ETBGTileState::Selected);

	if (Unit->CanMove())
	{
		for (ATBGTile* Tile : GetTilesInSteps(Unit->GetTile(), Unit->GetMoveRange()))
		{
			Tile->SetState(ETBGTileState::Move);
		}
	}

	if (Unit->CanAttack())
	{
		for (ATBGUnit* Other : Units)
		{
			if (Other->GetTeam() != Unit->GetTeam() && GetDistance(Unit->GetTile(), Other->GetTile()) <= Unit->GetAttackRange())
			{
				Other->GetTile()->SetState(ETBGTileState::Attack);
			}
		}
	}
}

ATBGUnit* ATBGGameMode::GetUnitOnTile(const ATBGTile* Tile) const
{
	for (ATBGUnit* Unit : Units)
	{
		if (Unit->GetTile() == Tile)
		{
			return Unit;
		}
	}
	return nullptr;
}

int32 ATBGGameMode::CountUnits(ETBGTeam Team) const
{
	int32 Count = 0;
	for (ATBGUnit* Unit : Units)
	{
		if (Unit->GetTeam() == Team)
		{
			Count++;
		}
	}
	return Count;
}

FIntPoint ATBGGameMode::GetGridPosition(const AActor* Actor) const
{
	const FVector Location = Actor->GetActorLocation();
	return FIntPoint(FMath::RoundToInt(Location.X / TileSize), FMath::RoundToInt(Location.Y / TileSize));
}

ATBGTile* ATBGGameMode::GetTileAt(const FIntPoint& Position) const
{
	for (ATBGTile* Tile : Tiles)
	{
		if (GetGridPosition(Tile) == Position)
		{
			return Tile;
		}
	}
	return nullptr;
}

TArray<ATBGTile*> ATBGGameMode::GetNeighbours(const ATBGTile* Tile) const
{
	const FIntPoint Position = GetGridPosition(Tile);
	const FIntPoint Offsets[] = { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) };

	TArray<ATBGTile*> Neighbours;
	for (const FIntPoint& Offset : Offsets)
	{
		// walls are places without a tile, so there is nothing to find there
		ATBGTile* Neighbour = GetTileAt(Position + Offset);
		if (Neighbour)
		{
			Neighbours.Add(Neighbour);
		}
	}
	return Neighbours;
}

TArray<ATBGTile*> ATBGGameMode::GetTilesInSteps(ATBGTile* Start, int32 Steps) const
{
	// spreads out step by step: first the tiles 1 step away, then 2 steps away and so on
	TArray<ATBGTile*> Found;
	TArray<ATBGTile*> Current;
	Current.Add(Start);

	for (int32 Step = 0; Step < Steps; Step++)
	{
		TArray<ATBGTile*> Next;
		for (ATBGTile* Tile : Current)
		{
			for (ATBGTile* Neighbour : GetNeighbours(Tile))
			{
				if (!GetUnitOnTile(Neighbour) && !Found.Contains(Neighbour))
				{
					Found.Add(Neighbour);
					Next.Add(Neighbour);
				}
			}
		}
		Current = Next;
	}
	return Found;
}

int32 ATBGGameMode::GetDistance(const ATBGTile* A, const ATBGTile* B) const
{
	const FIntPoint Difference = GetGridPosition(A) - GetGridPosition(B);
	return FMath::Abs(Difference.X) + FMath::Abs(Difference.Y);
}

ATBGUnit* ATBGGameMode::FindUnitWithActions() const
{
	for (ATBGUnit* Unit : Units)
	{
		if (Unit->GetTeam() == CurrentTeam && (Unit->CanMove() || Unit->CanAttack()))
		{
			return Unit;
		}
	}
	return nullptr;
}

ATBGUnit* ATBGGameMode::FindClosestEnemy(const ATBGUnit* Unit) const
{
	ATBGUnit* Closest = nullptr;
	int32 ClosestDistance = MAX_int32;
	for (ATBGUnit* Other : Units)
	{
		if (Other->GetTeam() != Unit->GetTeam())
		{
			const int32 Distance = GetDistance(Unit->GetTile(), Other->GetTile());
			if (Distance < ClosestDistance)
			{
				Closest = Other;
				ClosestDistance = Distance;
			}
		}
	}
	return Closest;
}

void ATBGGameMode::MoveIntoRange(ATBGUnit* Unit, ATBGTile* TargetTile)
{
	TArray<ATBGTile*> Reachable = GetTilesInSteps(Unit->GetTile(), Unit->GetMoveRange());

	// nearest tiles come first, so this is the shortest move that puts the target in range
	for (ATBGTile* Tile : Reachable)
	{
		if (GetDistance(Tile, TargetTile) <= Unit->GetAttackRange())
		{
			Unit->MoveToTile(Tile);
			return;
		}
	}

	// too far for now: look further and further from the target until there's a tile the unit can get to
	for (int32 Steps = 1; Steps <= Tiles.Num(); Steps++)
	{
		for (ATBGTile* Tile : GetTilesInSteps(TargetTile, Steps))
		{
			if (Reachable.Contains(Tile))
			{
				Unit->MoveToTile(Tile);
				return;
			}
		}
	}
}

void ATBGGameMode::PlayAIUnit(ATBGUnit* Unit)
{
	ATBGUnit* Target = FindClosestEnemy(Unit);
	if (!Target)
	{
		return;
	}
	ATBGTile* TargetTile = Target->GetTile();

	if (GetDistance(Unit->GetTile(), TargetTile) > Unit->GetAttackRange())
	{
		MoveIntoRange(Unit, TargetTile);
	}

	// yellow shows who acted, red shows who got hit
	ShowOptions(nullptr);
	Unit->GetTile()->SetState(ETBGTileState::Selected);

	if (GetDistance(Unit->GetTile(), TargetTile) <= Unit->GetAttackRange())
	{
		TargetTile->SetState(ETBGTileState::Attack);
		Unit->Attack(Target);
	}
	Unit->UseAllActions();
}
