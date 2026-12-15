#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TBGTypes.h"
#include "TBGGameMode.generated.h"

class ATBGTile;
class ATBGUnit;

UCLASS(Abstract)
class TURNBASEDGAME_API ATBGGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATBGGameMode();

	virtual void Tick(float DeltaSeconds) override;

	void EndTurn();
	void OnUnitKilled(ATBGUnit* Unit);
	void Restart();

	// colors the tiles: where the unit can go and who it can attack
	void ShowOptions(const ATBGUnit* Unit);

	ATBGUnit* GetUnitOnTile(const ATBGTile* Tile) const;
	int32 CountUnits(ETBGTeam Team) const;

	ETBGTeam GetCurrentTeam() const { return CurrentTeam; }
	int32 GetRound() const { return Round; }
	bool IsGameOver() const { return bGameOver; }
	ETBGTeam GetWinner() const { return Winner; }
	bool IsAITurn() const { return bRedIsAI && CurrentTeam == ETBGTeam::Red && !bGameOver; }

protected:
	virtual void BeginPlay() override;

	// distance between the centers of two tiles, in cm
	UPROPERTY(EditDefaultsOnly, Category = "Board")
	double TileSize = 200.0;

	// when it's off, two people play on one computer
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	bool bRedIsAI = true;

	// seconds between the AI's units
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	float AIDelay = 0.8f;

private:
	ATBGUnit* FindUnitWithActions() const;
	ATBGUnit* FindClosestEnemy(const ATBGUnit* Unit) const;
	void MoveIntoRange(ATBGUnit* Unit, ATBGTile* TargetTile);
	void PlayAIUnit(ATBGUnit* Unit);

	FIntPoint GetGridPosition(const AActor* Actor) const;
	ATBGTile* GetTileAt(const FIntPoint& Position) const;
	TArray<ATBGTile*> GetNeighbours(const ATBGTile* Tile) const;
	TArray<ATBGTile*> GetTilesInSteps(ATBGTile* Start, int32 Steps) const;
	int32 GetDistance(const ATBGTile* A, const ATBGTile* B) const;

	UPROPERTY()
	TArray<TObjectPtr<ATBGTile>> Tiles;

	UPROPERTY()
	TArray<TObjectPtr<ATBGUnit>> Units;

	ETBGTeam CurrentTeam = ETBGTeam::Blue;
	ETBGTeam Winner = ETBGTeam::Blue;
	int32 Round = 1;
	bool bGameOver = false;
	float AITimer = 0.f;
};
