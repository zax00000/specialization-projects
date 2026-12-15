#include "PBGameMode.h"
#include "PBBall.h"
#include "PBLauncher.h"
#include "PBPeg.h"

#include "Algo/RandomShuffle.h"
#include "Camera/CameraActor.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

APBGameMode::APBGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APBGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
	// no pawn, the player looks through the camera placed in the level
	NewPlayer->SetViewTarget(UGameplayStatics::GetActorOfClass(this, ACameraActor::StaticClass()));
}

void APBGameMode::BeginPlay()
{
	Super::BeginPlay();

	const FString MapName = UGameplayStatics::GetCurrentLevelName(this, true);
	for (int32 i = 0; i < Levels.Num(); ++i)
	{
		if (Levels[i].GetAssetName() == MapName)
		{
			LevelIndex = i;
		}
	}

	TArray<AActor*> FoundPegs;
	UGameplayStatics::GetAllActorsOfClass(this, APBPeg::StaticClass(), FoundPegs);
	for (AActor* Actor : FoundPegs)
	{
		Pegs.Add(Cast<APBPeg>(Actor));
	}
	Launcher = Cast<APBLauncher>(UGameplayStatics::GetActorOfClass(this, APBLauncher::StaticClass()));
	if (!Launcher || !BallClass)
	{
		UE_LOG(LogTemp, Error, TEXT("The level needs a BP_Launcher and BP_GameMode a Ball Class"));
		return;
	}

	// random orange pegs every attempt
	Algo::RandomShuffle(Pegs);
	const int32 OrangeCount = FMath::Max(1, FMath::RoundToInt(Pegs.Num() * OrangeShare));
	for (int32 i = 0; i < OrangeCount && i < Pegs.Num(); ++i)
	{
		Pegs[i]->SetPegType(EPBPegType::Orange);
	}
	OrangeTotal = GetOrangeLeft();

	BallsLeft = StartBalls;
	StartTurn();
}

void APBGameMode::StartTurn()
{
	State = EPBPlayState::Aiming;
	Launcher->SetLoaded(true);
}

void APBGameMode::Fire()
{
	if (State != EPBPlayState::Aiming || !Launcher || !BallClass)
	{
		return;
	}

	--BallsLeft;
	Ball = GetWorld()->SpawnActor<APBBall>(BallClass, FTransform(Launcher->GetMuzzleLocation()));
	Ball->Launch(Launcher->GetLaunchVelocity());
	Launcher->SetLoaded(false);
	State = EPBPlayState::BallInPlay;
}

void APBGameMode::OnBallHitPeg(APBPeg* Peg)
{
	if (State != EPBPlayState::BallInPlay || Peg->IsLit())
	{
		return;
	}

	Peg->Light();
	LitPegs.Add(Peg);
	if (Peg->GetPegType() == EPBPegType::Orange)
	{
		Score += OrangeScore;
	}
	else
	{
		Score += BlueScore;
	}
}

void APBGameMode::OnBallCaught(APBBall* InBall)
{
	// free ball
	++BallsLeft;
	OnBallLost(InBall);
}

void APBGameMode::OnBallLost(APBBall* InBall)
{
	if (InBall == Ball && State == EPBPlayState::BallInPlay)
	{
		Ball->Destroy();
		Ball = nullptr;
		RemoveLitPegs();
		FinishTurn();
	}
}

void APBGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (State != EPBPlayState::BallInPlay || !Ball)
	{
		return;
	}

	// ball stuck on lit pegs: remove them, still stuck after that: end the turn
	if (Ball->GetStuckTime() > 1.f && LitPegs.Num() > 0)
	{
		RemoveLitPegs();
		// a resting body falls asleep, it wouldn't fall otherwise
		Ball->WakeUp();
	}
	else if (Ball->GetStuckTime() > 4.f)
	{
		OnBallLost(Ball);
	}
}

void APBGameMode::RemoveLitPegs()
{
	for (APBPeg* Peg : LitPegs)
	{
		Pegs.Remove(Peg);
		Peg->Destroy();
	}
	LitPegs.Reset();
}

void APBGameMode::FinishTurn()
{
	if (GetOrangeLeft() == 0)
	{
		State = EPBPlayState::LevelWon;
	}
	else if (BallsLeft <= 0)
	{
		State = EPBPlayState::LevelLost;
	}
	else
	{
		StartTurn();
	}
}

void APBGameMode::OpenLevel(int32 Index)
{
	if (Levels.Num() == 0)
	{
		return;
	}
	// after the last level start from the first one again
	if (Index < 0 || Index >= Levels.Num())
	{
		Index = 0;
	}
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, Levels[Index]);
}

void APBGameMode::Continue()
{
	if (State == EPBPlayState::LevelWon)
	{
		OpenLevel(LevelIndex + 1);
	}
	else if (State == EPBPlayState::LevelLost)
	{
		OpenLevel(LevelIndex);
	}
}

FString APBGameMode::GetLevelName() const
{
	FString Name = UGameplayStatics::GetCurrentLevelName(this, true);
	Name.RemoveFromStart(TEXT("Lvl_"));
	return Name;
}

int32 APBGameMode::GetOrangeLeft() const
{
	int32 Count = 0;
	for (const APBPeg* Peg : Pegs)
	{
		if (Peg->GetPegType() == EPBPegType::Orange && !Peg->IsLit())
		{
			++Count;
		}
	}
	return Count;
}