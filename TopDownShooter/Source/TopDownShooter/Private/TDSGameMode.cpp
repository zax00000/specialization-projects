#include "TDSGameMode.h"
#include "TDSEnemy.h"

#include "Engine/TargetPoint.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

ATDSGameMode::ATDSGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ATDSGameMode::BeginPlay()
{
	Super::BeginPlay();

	EnemiesToSpawn = EnemyCount;
	SpawnTimer = FirstSpawnInterval;
}

void ATDSGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (State != ETDSPlayState::Playing || EnemiesToSpawn == 0)
	{
		return;
	}

	SpawnTimer -= DeltaSeconds;
	if (SpawnTimer > 0.f)
	{
		return;
	}

	if (SpawnEnemy())
	{
		EnemiesToSpawn--;
		EnemiesAlive++;

		// 0 at the start of the game, 1 at the end
		const float Progress = 1.f - (float)EnemiesToSpawn / EnemyCount;
		SpawnTimer = FMath::Lerp(FirstSpawnInterval, LastSpawnInterval, Progress);
	}
}

bool ATDSGameMode::SpawnEnemy()
{
	// the spawn points are TargetPoints placed in the level
	TArray<AActor*> SpawnPoints;
	UGameplayStatics::GetAllActorsOfClass(this, ATargetPoint::StaticClass(), SpawnPoints);
	APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	if (SpawnPoints.Num() == 0 || EnemyClasses.Num() == 0 || !Hero)
	{
		return false;
	}

	// when the point is too close to the hero, another one gets picked next frame
	const int32 PointIndex = FMath::RandRange(0, SpawnPoints.Num() - 1);
	AActor* Point = SpawnPoints[PointIndex];
	if (FVector::Dist(Point->GetActorLocation(), Hero->GetActorLocation()) < MinSpawnDistance)
	{
		return false;
	}

	const int32 ClassIndex = FMath::RandRange(0, EnemyClasses.Num() - 1);
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
	ATDSEnemy* Enemy = GetWorld()->SpawnActor<ATDSEnemy>(EnemyClasses[ClassIndex], Point->GetActorTransform(), Params);
	return Enemy != nullptr;
}

void ATDSGameMode::OnEnemyKilled()
{
	EnemiesAlive--;
	if (State == ETDSPlayState::Playing && GetEnemiesLeft() == 0)
	{
		State = ETDSPlayState::Won;
	}
}

void ATDSGameMode::OnHeroKilled()
{
	State = ETDSPlayState::Lost;
}

void ATDSGameMode::Restart()
{
	if (State != ETDSPlayState::Playing)
	{
		const FString LevelName = UGameplayStatics::GetCurrentLevelName(this);
		UGameplayStatics::OpenLevel(this, FName(*LevelName));
	}
}
