#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ISRailway.generated.h"

class AISTerrain;
class AISTrain;
class UInstancedStaticMeshComponent;
class UProceduralMeshComponent;
struct FISTrack;

// the stations the player builds and the tracks between them. Every station is joined to the one built before it,
// the track takes the shortest way over the tiles and has its own train.
// The look (materials, the sleeper and station meshes, the train) is set in BP_Railway.
UCLASS(Abstract)
class ISLANDSHAPER_API AISRailway : public AActor
{
	GENERATED_BODY()

public:
	AISRailway();

	// one station per tile, only on a tile a track can use
	void AddStation(FIntPoint Tile);
	void RemoveStation(FIntPoint Tile);
	void RemoveAllStations();

	// builds all the tracks again, after every change of the ground or the stations
	void Rebuild();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Railway")
	TObjectPtr<UProceduralMeshComponent> Rails;

	// both are a 1 m cube, scaled to the sizes below
	UPROPERTY(VisibleAnywhere, Category = "Railway")
	TObjectPtr<UInstancedStaticMeshComponent> Sleepers;

	UPROPERTY(VisibleAnywhere, Category = "Railway")
	TObjectPtr<UInstancedStaticMeshComponent> StationMarkers;

	UPROPERTY(EditDefaultsOnly, Category = "Railway")
	TSubclassOf<AISTrain> TrainClass;

	// all sizes in cm: along the track, across it, up
	UPROPERTY(EditDefaultsOnly, Category = "Railway")
	FVector SleeperSize = FVector(20.f, 140.f, 10.f);

	UPROPERTY(EditDefaultsOnly, Category = "Railway")
	float SleeperGap = 60.f;

	UPROPERTY(EditDefaultsOnly, Category = "Railway")
	FVector StationSize = FVector(180.f, 180.f, 40.f);

	// from the middle of the track to each rail
	UPROPERTY(EditDefaultsOnly, Category = "Railway")
	float RailGap = 40.f;

	// the height of one rail, at the bottom it is twice as wide
	UPROPERTY(EditDefaultsOnly, Category = "Railway")
	float RailSize = 10.f;

	// the rail mesh is made of straight pieces this long
	UPROPERTY(EditDefaultsOnly, Category = "Railway")
	float RailStep = 20.f;

private:
	void AddRail(const FISTrack& Track, float Side, TArray<FVector>& Vertices, TArray<FVector>& Normals, TArray<int32>& Triangles) const;
	void AddSleepers(const FISTrack& Track);

	UPROPERTY()
	TObjectPtr<AISTerrain> Terrain;

	// in the order they were built
	TArray<FIntPoint> Stations;

	// one per track, the track from station N to station N + 1 has train N
	UPROPERTY()
	TArray<TObjectPtr<AISTrain>> Trains;
};
