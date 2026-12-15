#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PBTypes.h"
#include "PBGameMode.generated.h"

class APBBall;
class APBLauncher;
class APBPeg;
class UWorld;

UCLASS(Abstract)
class PEBBLE_API APBGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APBGameMode();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;

	void Fire();
	void OpenLevel(int32 Index);
	void Continue();

	void OnBallHitPeg(APBPeg* Peg);
	void OnBallCaught(APBBall* InBall);
	void OnBallLost(APBBall* InBall);

	EPBPlayState GetPlayState() const { return State; }
	int32 GetLevelIndex() const { return LevelIndex; }
	int32 GetLevelCount() const { return Levels.Num(); }
	FString GetLevelName() const;
	int32 GetScore() const { return Score; }
	int32 GetBallsLeft() const { return BallsLeft; }
	int32 GetOrangeTotal() const { return OrangeTotal; }
	int32 GetOrangeLeft() const;
	APBLauncher* GetLauncher() const { return Launcher; }

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Pebble")
	TSubclassOf<APBBall> BallClass;

	UPROPERTY(EditDefaultsOnly, Category = "Pebble")
	TArray<TSoftObjectPtr<UWorld>> Levels;

	UPROPERTY(EditDefaultsOnly, Category = "Pebble")
	int32 StartBalls = 10;

	// part of the pegs that turns orange, random every attempt
	UPROPERTY(EditDefaultsOnly, Category = "Pebble", meta = (ClampMin = "0", ClampMax = "1"))
	double OrangeShare = 0.2;

	UPROPERTY(EditDefaultsOnly, Category = "Pebble")
	int32 BlueScore = 10;

	UPROPERTY(EditDefaultsOnly, Category = "Pebble")
	int32 OrangeScore = 100;

private:
	void StartTurn();
	void FinishTurn();
	void RemoveLitPegs();

	UPROPERTY()
	TObjectPtr<APBLauncher> Launcher;

	UPROPERTY()
	TObjectPtr<APBBall> Ball;

	UPROPERTY()
	TArray<TObjectPtr<APBPeg>> Pegs;

	// hit this turn
	UPROPERTY()
	TArray<TObjectPtr<APBPeg>> LitPegs;

	EPBPlayState State = EPBPlayState::Aiming;
	int32 LevelIndex = -1;
	int32 Score = 0;
	int32 BallsLeft = 0;
	int32 OrangeTotal = 0;
};