#include "ISTerrain.h"

#include "Math/RandomStream.h"
#include "ProceduralMeshComponent.h"

AISTerrain::AISTerrain()
{
	Mesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	// the collision is made again after every change, in the background so the game doesn't stop
	Mesh->bUseAsyncCooking = true;
}

void AISTerrain::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// the world is also shown in the editor
	Generate(Seed);
}

void AISTerrain::BeginPlay()
{
	Super::BeginPlay();

	Generate(Seed);
}

void AISTerrain::Generate(int32 NewSeed)
{
	Seed = NewSeed;
	FRandomStream Random(Seed);
	NoiseOffset = FVector2D(Random.FRandRange(-10000.f, 10000.f), Random.FRandRange(-10000.f, 10000.f));

	// four layers of Perlin noise rounded to whole steps, everything below 0 becomes water at 0
	Heights.SetNum(Corners * Corners);
	for (int32 Y = 0; Y < Corners; Y++)
	{
		for (int32 X = 0; X < Corners; X++)
		{
			const float Noise = GetPerlin(X, Y, 0.03f) * 5.f - GetPerlin(X, Y, 0.06f) * 4.f
				+ GetPerlin(X, Y, 0.09f) * 1.f + GetPerlin(X, Y, 0.12f) * 0.5f;
			Heights[Y * Corners + X] = FMath::Clamp(FMath::RoundToInt32(Noise), 0, MaxHeight);
		}
	}
	BuildMesh();
}

void AISTerrain::ChangeCorner(FIntPoint Corner, int32 Change)
{
	if (IsInside(Corner))
	{
		SetHeight(Corner, FMath::Clamp(GetHeight(Corner) + Change, 0, MaxHeight));
		BuildMesh();
	}
}

void AISTerrain::ChangeTile(FIntPoint Tile, int32 Change)
{
	const FIntPoint TileCorners[] = { Tile, Tile + FIntPoint(1, 0), Tile + FIntPoint(1, 1), Tile + FIntPoint(0, 1) };
	for (const FIntPoint& Corner : TileCorners)
	{
		if (IsInside(Corner))
		{
			SetHeight(Corner, FMath::Clamp(GetHeight(Corner) + Change, 0, MaxHeight));
		}
	}
	BuildMesh();
}

FIntPoint AISTerrain::GetCornerAt(const FVector& Location) const
{
	const FVector Local = (Location - GetActorLocation()) / TileSize + FVector((Corners - 1) * 0.5f);
	return FIntPoint(FMath::RoundToInt32(Local.X), FMath::RoundToInt32(Local.Y));
}

FIntPoint AISTerrain::GetTileAt(const FVector& Location) const
{
	const FVector Local = (Location - GetActorLocation()) / TileSize + FVector((Corners - 1) * 0.5f);
	// a hit right on the edge of the island can be a tiny bit outside the grid, the last tile starts at the corner before the last one
	const int32 X = FMath::Clamp(FMath::FloorToInt32(Local.X), 0, Corners - 2);
	const int32 Y = FMath::Clamp(FMath::FloorToInt32(Local.Y), 0, Corners - 2);
	return FIntPoint(X, Y);
}

FVector AISTerrain::GetCornerLocation(FIntPoint Corner) const
{
	return GetActorLocation() + GetLocalPosition(Corner);
}

float AISTerrain::GetPerlin(int32 X, int32 Y, float Scale) const
{
	// Unreal's Perlin noise is between -1 and 1, the formula wants it between 0 and 1
	return (FMath::PerlinNoise2D(FVector2D(X, Y) * Scale + NoiseOffset) + 1.f) * 0.5f;
}

void AISTerrain::BuildMesh()
{
	FISMeshSection Land;
	FISMeshSection Water;
	for (int32 Y = 0; Y < Corners - 1; Y++)
	{
		for (int32 X = 0; X < Corners - 1; X++)
		{
			const FIntPoint P0(X, Y);
			const FIntPoint P1(X + 1, Y);
			const FIntPoint P2(X + 1, Y + 1);
			const FIntPoint P3(X, Y + 1);

			// the tile is cut from P0 to P2 when those two corners are at the same height, otherwise from P1 to P3
			if (GetHeight(P0) == GetHeight(P2))
			{
				AddTriangle(P0, P1, P2, Land, Water);
				AddTriangle(P0, P2, P3, Land, Water);
			}
			else
			{
				AddTriangle(P0, P1, P3, Land, Water);
				AddTriangle(P1, P2, P3, Land, Water);
			}
		}
	}

	// section 0 is the land, section 1 the water, each has its own material. Both get collision for the mouse.
	Mesh->CreateMeshSection_LinearColor(0, Land.Vertices, Land.Triangles, Land.Normals, Land.UVs, Land.Colors, TArray<FProcMeshTangent>(), true);
	Mesh->CreateMeshSection_LinearColor(1, Water.Vertices, Water.Triangles, Water.Normals, Water.UVs, Water.Colors, TArray<FProcMeshTangent>(), true);
	Mesh->SetMaterial(0, LandMaterial);
	Mesh->SetMaterial(1, WaterMaterial);
}

void AISTerrain::AddTriangle(FIntPoint A, FIntPoint B, FIntPoint C, FISMeshSection& Land, FISMeshSection& Water) const
{
	const bool bWater = GetHeight(A) == 0 && GetHeight(B) == 0 && GetHeight(C) == 0;
	const bool bFlat = GetHeight(A) == GetHeight(B) && GetHeight(B) == GetHeight(C);
	FISMeshSection& Section = bWater ? Water : Land;

	// three vertices of its own, so every triangle has its own flat normal
	const FIntPoint Points[] = { A, B, C };
	const FVector Positions[] = { GetLocalPosition(A), GetLocalPosition(B), GetLocalPosition(C) };
	const FVector Normal = FVector::CrossProduct(Positions[1] - Positions[0], Positions[2] - Positions[0]).GetSafeNormal();
	const int32 Start = Section.Vertices.Num();
	for (int32 Index = 0; Index < 3; Index++)
	{
		Section.Vertices.Add(Positions[Index]);
		Section.Normals.Add(Normal);
		// the texture fits one tile
		Section.UVs.Add(FVector2D(Points[Index].X, Points[Index].Y));
		Section.Colors.Add(bFlat ? FLinearColor::White : SlopeColor);
	}

	// the corners come counterclockwise seen from above, Unreal needs them the other way round to face up
	Section.Triangles.Add(Start);
	Section.Triangles.Add(Start + 2);
	Section.Triangles.Add(Start + 1);
}

void AISTerrain::SetHeight(FIntPoint Corner, int32 Height)
{
	Heights[Corner.Y * Corners + Corner.X] = Height;

	// a neighbour more than one step away follows, so no slope is steeper than one step
	for (int32 Y = -1; Y <= 1; Y++)
	{
		for (int32 X = -1; X <= 1; X++)
		{
			const FIntPoint Neighbour = Corner + FIntPoint(X, Y);
			if (!IsInside(Neighbour))
			{
				continue;
			}
			if (GetHeight(Neighbour) > Height + 1)
			{
				SetHeight(Neighbour, Height + 1);
			}
			else if (GetHeight(Neighbour) < Height - 1)
			{
				SetHeight(Neighbour, Height - 1);
			}
		}
	}
}

FVector AISTerrain::GetLocalPosition(FIntPoint Corner) const
{
	// the middle of the world is at the actor
	return FVector((Corner.X - (Corners - 1) * 0.5f) * TileSize, (Corner.Y - (Corners - 1) * 0.5f) * TileSize, GetHeight(Corner) * HeightStep);
}

bool AISTerrain::IsInside(FIntPoint Corner) const
{
	return Corner.X >= 0 && Corner.Y >= 0 && Corner.X < Corners && Corner.Y < Corners;
}

EISTileType AISTerrain::GetTileType(FIntPoint Tile) const
{
	if (!IsInside(Tile) || !IsInside(Tile + FIntPoint(1, 1)))
	{
		return EISTileType::None;
	}

	const int32 H00 = GetHeight(Tile);
	const int32 H10 = GetHeight(Tile + FIntPoint(1, 0));
	const int32 H11 = GetHeight(Tile + FIntPoint(1, 1));
	const int32 H01 = GetHeight(Tile + FIntPoint(0, 1));
	if (H00 == H10 && H10 == H11 && H11 == H01)
	{
		// a flat tile at height 0 is water
		return H00 > 0 ? EISTileType::Flat : EISTileType::None;
	}
	// an even ramp: the two sides across it are level
	if ((H00 == H01 && H10 == H11) || (H00 == H10 && H01 == H11))
	{
		return EISTileType::Slope;
	}
	return EISTileType::None;
}

FVector AISTerrain::GetTileCenter(FIntPoint Tile) const
{
	return (GetCornerLocation(Tile) + GetCornerLocation(Tile + FIntPoint(1, 0))
		+ GetCornerLocation(Tile + FIntPoint(1, 1)) + GetCornerLocation(Tile + FIntPoint(0, 1))) / 4.f;
}

TArray<FIntPoint> AISTerrain::GetLinks(FIntPoint Tile) const
{
	TArray<FIntPoint> Links;
	const EISTileType Type = GetTileType(Tile);

	const FIntPoint Straight[] = { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) };
	for (const FIntPoint& Direction : Straight)
	{
		// a track can't go from one ramp straight onto another one
		const EISTileType NextType = GetTileType(Tile + Direction);
		if (NextType != EISTileType::None && !(Type == EISTileType::Slope && NextType == EISTileType::Slope))
		{
			Links.Add(Tile + Direction);
		}
	}

	const FIntPoint Diagonal[] = { FIntPoint(1, 1), FIntPoint(1, -1), FIntPoint(-1, 1), FIntPoint(-1, -1) };
	for (const FIntPoint& Direction : Diagonal)
	{
		// diagonally only from flat to flat
		if (Type == EISTileType::Flat && GetTileType(Tile + Direction) == EISTileType::Flat)
		{
			Links.Add(Tile + Direction);
		}
	}
	return Links;
}

float AISTerrain::GetGuess(FIntPoint From, FIntPoint To) const
{
	// the straight distance, going up or down counts extra so the track keeps to flat ground
	const FVector A = GetTileCenter(From);
	const FVector B = GetTileCenter(To);
	return FVector::Dist(A, B) + FMath::Abs(A.Z - B.Z) * 4.f;
}

TArray<FIntPoint> AISTerrain::FindPath(FIntPoint Start, FIntPoint Goal) const
{
	TArray<FIntPoint> Path;
	if (GetTileType(Start) == EISTileType::None || GetTileType(Goal) == EISTileType::None)
	{
		return Path;
	}

	// Cost: the shortest known way from the start, Score: the cost plus the guess of the rest,
	// Parent: the tile that shortest way came from
	TArray<FIntPoint> Open;
	TSet<FIntPoint> Closed;
	TMap<FIntPoint, float> Cost;
	TMap<FIntPoint, float> Score;
	TMap<FIntPoint, FIntPoint> Parent;
	Open.Add(Start);
	Cost.Add(Start, 0.f);
	Score.Add(Start, GetGuess(Start, Goal));

	while (Open.Num() > 0)
	{
		// the open tile with the best score goes next
		int32 Best = 0;
		for (int32 Index = 1; Index < Open.Num(); Index++)
		{
			if (Score[Open[Index]] < Score[Open[Best]])
			{
				Best = Index;
			}
		}
		const FIntPoint Current = Open[Best];
		Open.RemoveAt(Best);

		if (Current == Goal)
		{
			// walk back from the goal to the start
			Path.Add(Goal);
			while (Path[0] != Start)
			{
				Path.Insert(Parent[Path[0]], 0);
			}
			return Path;
		}
		Closed.Add(Current);

		for (const FIntPoint& Next : GetLinks(Current))
		{
			const float NewCost = Cost[Current] + FVector::Dist(GetTileCenter(Current), GetTileCenter(Next));
			if (!Closed.Contains(Next) && (!Cost.Contains(Next) || NewCost < Cost[Next]))
			{
				Cost.Add(Next, NewCost);
				Score.Add(Next, NewCost + GetGuess(Next, Goal));
				Parent.Add(Next, Current);
				Open.AddUnique(Next);
			}
		}
	}
	return Path;
}
