#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ISTerrain.generated.h"

class UMaterialInterface;
class UProceduralMeshComponent;

// the arrays of one mesh section
struct FISMeshSection
{
	TArray<FVector> Vertices;
	TArray<FVector> Normals;
	TArray<FVector2D> UVs;
	TArray<FLinearColor> Colors;
	TArray<int32> Triangles;
};

// a track can be built on a flat tile or on an even ramp, never on water
enum class EISTileType : uint8
{
	None,
	Flat,
	Slope
};

// a tile world: a grid of corners with whole number heights, every tile is drawn as two flat triangles.
// Triangles at height 0 are water, they go to a second mesh section with its own material.
UCLASS(Abstract)
class ISLANDSHAPER_API AISTerrain : public AActor
{
	GENERATED_BODY()

public:
	AISTerrain();

	// a new world, every seed gives another one
	void Generate(int32 NewSeed);

	// one step up (1) or down (-1), for one corner or for the four corners of a tile
	void ChangeCorner(FIntPoint Corner, int32 Change);
	void ChangeTile(FIntPoint Tile, int32 Change);

	// the corner closest to a point on the ground, and the tile the point is on
	FIntPoint GetCornerAt(const FVector& Location) const;
	FIntPoint GetTileAt(const FVector& Location) const;
	FVector GetCornerLocation(FIntPoint Corner) const;

	// the tiles are the nodes of a graph, a track can go from a tile to the tiles it is linked with
	EISTileType GetTileType(FIntPoint Tile) const;
	FVector GetTileCenter(FIntPoint Tile) const;

	// the shortest way over the tiles from one tile to another (A*), empty when there is none
	TArray<FIntPoint> FindPath(FIntPoint Start, FIntPoint Goal) const;

	int32 GetSeed() const { return Seed; }
	float GetTileSize() const { return TileSize; }

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Terrain")
	TObjectPtr<UProceduralMeshComponent> Mesh;

	UPROPERTY(EditAnywhere, Category = "Terrain")
	TObjectPtr<UMaterialInterface> LandMaterial;

	UPROPERTY(EditAnywhere, Category = "Terrain")
	TObjectPtr<UMaterialInterface> WaterMaterial;

	// corners on each side, there is one tile less
	UPROPERTY(EditAnywhere, Category = "Terrain")
	int32 Corners = 64;

	UPROPERTY(EditAnywhere, Category = "Terrain")
	float TileSize = 200.f;

	// one height step in cm
	UPROPERTY(EditAnywhere, Category = "Terrain")
	float HeightStep = 100.f;

	UPROPERTY(EditAnywhere, Category = "Terrain")
	int32 MaxHeight = 12;

	UPROPERTY(EditAnywhere, Category = "Terrain")
	int32 Seed = 1;

	// the land material multiplies its texture with the vertex color: white on flat triangles, this on slopes
	UPROPERTY(EditAnywhere, Category = "Terrain")
	FLinearColor SlopeColor = FLinearColor(0.75f, 0.62f, 0.42f);

private:
	float GetPerlin(int32 X, int32 Y, float Scale) const;
	void BuildMesh();
	void AddTriangle(FIntPoint A, FIntPoint B, FIntPoint C, FISMeshSection& Land, FISMeshSection& Water) const;
	void SetHeight(FIntPoint Corner, int32 Height);
	int32 GetHeight(FIntPoint Corner) const { return Heights[Corner.Y * Corners + Corner.X]; }
	FVector GetLocalPosition(FIntPoint Corner) const;
	bool IsInside(FIntPoint Corner) const;
	TArray<FIntPoint> GetLinks(FIntPoint Tile) const;
	float GetGuess(FIntPoint From, FIntPoint To) const;

	// one per corner, in height steps
	TArray<int32> Heights;

	// moves the noise to another place for every seed
	FVector2D NoiseOffset = FVector2D::ZeroVector;
};
