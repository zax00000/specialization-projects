#include "RTGameMode.h"
#include "RTSite.h"
#include "RTTribe.h"

#include "Kismet/GameplayStatics.h"

ARTGameMode::ARTGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ARTGameMode::BeginPlay()
{
	Super::BeginPlay();

	TArray<AActor*> Found;
	UGameplayStatics::GetAllActorsOfClass(this, ARTTribe::StaticClass(), Found);
	for (AActor* Actor : Found)
	{
		Tribes.Add(Cast<ARTTribe>(Actor));
	}

	UGameplayStatics::GetAllActorsOfClass(this, ARTSite::StaticClass(), Found);
	for (AActor* Actor : Found)
	{
		Sites.Add(Cast<ARTSite>(Actor));
	}
}

void ARTGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!WinnerText.IsEmpty())
	{
		return;
	}

	TurnTimer += DeltaSeconds;
	if (TurnTimer >= SecondsPerTurn)
	{
		TurnTimer -= SecondsPerTurn;
		NextTurn();
	}
}

void ARTGameMode::NextTurn()
{
	Turn++;
	for (ARTTribe* Tribe : Tribes)
	{
		// a tribe without villages is out of the game, and nobody plays on after the last enemy is out
		if (Tribe->GetVillages() > 0 && GetTribesInGame() > 1)
		{
			Tribe->TakeTurn(Turn);
		}
	}
	CheckGameOver();
}

void ARTGameMode::CheckGameOver()
{
	if (GetTribesInGame() == 1)
	{
		for (ARTTribe* Tribe : Tribes)
		{
			if (Tribe->GetVillages() > 0)
			{
				WinnerText = Tribe->GetTribeName() + TEXT(" wins!");
			}
		}
	}
	else if (Turn >= MaxTurns)
	{
		// out of turns: the most villages wins
		ARTTribe* Best = nullptr;
		bool bDraw = false;
		for (ARTTribe* Tribe : Tribes)
		{
			if (!Best || Tribe->GetVillages() > Best->GetVillages())
			{
				Best = Tribe;
				bDraw = false;
			}
			else if (Tribe->GetVillages() == Best->GetVillages())
			{
				bDraw = true;
			}
		}

		if (bDraw)
		{
			WinnerText = TEXT("Draw!");
		}
		else
		{
			WinnerText = Best->GetTribeName() + TEXT(" wins!");
		}
	}

	if (!WinnerText.IsEmpty())
	{
		AddEvent(FString::Printf(TEXT("Turn %d: %s"), Turn, *WinnerText));
	}
}

int32 ARTGameMode::GetTribesInGame() const
{
	int32 Count = 0;
	for (const ARTTribe* Tribe : Tribes)
	{
		if (Tribe->GetVillages() > 0)
		{
			Count++;
		}
	}
	return Count;
}

void ARTGameMode::AddEvent(const FString& Text)
{
	Events.Add(Text);
	if (Events.Num() > EventLines)
	{
		Events.RemoveAt(0);
	}
}

FString ARTGameMode::GetEventText() const
{
	return FString::Join(Events, TEXT("\n"));
}
