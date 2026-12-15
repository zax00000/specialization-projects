#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TDSGameMode.generated.h"

class ATDSEnemy;

UENUM()
enum class ETDSPlayState : uint8
{
	Playing,
	Won,
	Lost
};

UCLASS(Abstract)
class TOPDOWNSHOOTER_API ATDSGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATDSGameMode();

	virtual void Tick(float DeltaSeconds) override;

	void OnEnemyKilled();
	void OnHeroKilled();
	void Restart();

	ETDSPlayState GetPlayState() const { return State; }
	int32 GetEnemiesLeft() const { return EnemiesToSpawn + EnemiesAlive; }

protected:
	virtual void BeginPlay() override;

	// every spawn picks one of these at random
	UPROPERTY(EditDefaultsOnly, Category = "Enemies")
	TArray<TSubclassOf<ATDSEnemy>> EnemyClasses;

	UPROPERTY(EditDefaultsOnly, Category = "Enemies")
	int32 EnemyCount = 50;

	// seconds between spawns, it goes from the first number to the last during the game
	UPROPERTY(EditDefaultsOnly, Category = "Enemies")
	float FirstSpawnInterval = 1.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Enemies")
	float LastSpawnInterval = 0.35f;

	UPROPERTY(EditDefaultsOnly, Category = "Enemies")
	float MinSpawnDistance = 1000.f;

private:
	bool SpawnEnemy();

	ETDSPlayState State = ETDSPlayState::Playing;
	int32 EnemiesToSpawn = 0;
	int32 EnemiesAlive = 0;
	float SpawnTimer = 0.f;
};
