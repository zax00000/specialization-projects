#include "ISRailway.h"
#include "ISTerrain.h"
#include "ISTrack.h"
#include "ISTrain.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "ProceduralMeshComponent.h"

AISRailway::AISRailway()
{
	Rails = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Rails"));
	RootComponent = Rails;

	Sleepers = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Sleepers"));
	Sleepers->SetupAttachment(Rails);

	StationMarkers = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("StationMarkers"));
	StationMarkers->SetupAttachment(Rails);

	// the mouse looks through the railway at the ground
	Rails->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Sleepers->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	StationMarkers->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AISRailway::BeginPlay()
{
	Super::BeginPlay();

	Terrain = Cast<AISTerrain>(UGameplayStatics::GetActorOfClass(this, AISTerrain::StaticClass()));
}

void AISRailway::AddStation(FIntPoint Tile)
{
	if (Terrain->GetTileType(Tile) != EISTileType::None && !Stations.Contains(Tile))
	{
		Stations.Add(Tile);
		Rebuild();
	}
}

void AISRailway::RemoveStation(FIntPoint Tile)
{
	if (Stations.Remove(Tile) > 0)
	{
		Rebuild();
	}
}

void AISRailway::RemoveAllStations()
{
	Stations.Reset();
	Rebuild();
}

void AISRailway::Rebuild()
{
	Sleepers->ClearInstances();
	StationMarkers->ClearInstances();
	for (const FIntPoint& Station : Stations)
	{
		StationMarkers->AddInstance(FTransform(FRotator::ZeroRotator, Terrain->GetTileCenter(Station), StationSize / 100.f), true);
	}

	// one train for every track
	const int32 TrackCount = FMath::Max(Stations.Num() - 1, 0);
	while (Trains.Num() > TrackCount)
	{
		Trains.Pop()->Destroy();
	}
	while (Trains.Num() < TrackCount && TrainClass)
	{
		Trains.Add(GetWorld()->SpawnActor<AISTrain>(TrainClass));
	}

	TArray<FVector> Vertices;
	TArray<FVector> Normals;
	TArray<int32> Triangles;
	for (int32 Index = 1; Index < Stations.Num(); Index++)
	{
		FISTrack Track;
		const TArray<FIntPoint> Path = Terrain->FindPath(Stations[Index - 1], Stations[Index]);
		if (Path.Num() >= 2)
		{
			// the track goes through the middle of every tile on the way, on top of the sleepers
			TArray<FVector> Positions;
			for (const FIntPoint& Tile : Path)
			{
				Positions.Add(Terrain->GetTileCenter(Tile) + FVector(0.f, 0.f, SleeperSize.Z));
			}
			Track.Build(Positions, Terrain->GetTileSize() * 0.25f);
			AddRail(Track, RailGap, Vertices, Normals, Triangles);
			AddRail(Track, -RailGap, Vertices, Normals, Triangles);
			AddSleepers(Track);
		}

		// with no way between the stations the track stays empty and its train is hidden
		if (Trains.IsValidIndex(Index - 1))
		{
			Trains[Index - 1]->SetTrack(Track);
		}
	}
	Rails->CreateMeshSection(0, Vertices, Triangles, Normals, TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
}

void AISRailway::AddRail(const FISTrack& Track, float Side, TArray<FVector>& Vertices, TArray<FVector>& Normals, TArray<int32>& Triangles) const
{
	const int32 Count = FMath::Max(1, FMath::RoundToInt32(Track.Length / RailStep));
	for (int32 Index = 0; Index <= Count; Index++)
	{
		FVector Location;
		FVector Forward;
		Track.GetPose(Track.Length * Index / Count, Location, Forward);
		const FVector Up = FVector::UpVector;
		const FVector Right = FVector::CrossProduct(Up, Forward).GetSafeNormal();
		const FVector Base = Location + Right * Side;

		// the cross-section of the rail: four corners from the bottom right over the top to the bottom left
		const int32 Start = Vertices.Num();
		Vertices.Add(Base + Right * RailSize);
		Vertices.Add(Base + Right * RailSize * 0.5f + Up * RailSize);
		Vertices.Add(Base - Right * RailSize * 0.5f + Up * RailSize);
		Vertices.Add(Base - Right * RailSize);
		Normals.Add(Right);
		Normals.Add((Right + Up).GetSafeNormal());
		Normals.Add((Up - Right).GetSafeNormal());
		Normals.Add(-Right);

		// the three sides between this cross-section and the one before it, two triangles each
		if (Index > 0)
		{
			for (int32 Corner = 0; Corner < 3; Corner++)
			{
				const int32 Now = Start + Corner;
				const int32 Before = Now - 4;
				Triangles.Append({ Before, Now + 1, Before + 1 });
				Triangles.Append({ Before, Now, Now + 1 });
			}
		}
	}
}

void AISRailway::AddSleepers(const FISTrack& Track)
{
	const int32 Count = FMath::Max(1, FMath::RoundToInt32(Track.Length / SleeperGap));
	for (int32 Index = 0; Index <= Count; Index++)
	{
		FVector Location;
		FVector Forward;
		Track.GetPose(Track.Length * Index / Count, Location, Forward);
		// the sleeper lies under the track line and turns with it
		Location.Z -= SleeperSize.Z * 0.5f;
		Sleepers->AddInstance(FTransform(Forward.Rotation(), Location, SleeperSize / 100.f), true);
	}
}
