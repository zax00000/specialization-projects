#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RTGameMode.generated.h"

class ARTSite;
class ARTTribe;

// runs the turns: every few seconds each tribe that is still in the game takes one turn
UCLASS(Abstract)
class RIVALTRIBES_API ARTGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ARTGameMode();

	virtual void Tick(float DeltaSeconds) override;

	void AddEvent(const FString& Text);

	const TArray<TObjectPtr<ARTTribe>>& GetTribes() const { return Tribes; }
	const TArray<TObjectPtr<ARTSite>>& GetSites() const { return Sites; }
	int32 GetTurn() const { return Turn; }
	int32 GetMaxTurns() const { return MaxTurns; }
	FString GetEventText() const;

	// empty while the game is on
	FString GetWinnerText() const { return WinnerText; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Turns")
	float SecondsPerTurn = 0.6f;

	UPROPERTY(EditDefaultsOnly, Category = "Turns")
	int32 MaxTurns = 100;

	UPROPERTY(EditDefaultsOnly, Category = "Turns")
	int32 EventLines = 6;

private:
	void NextTurn();
	void CheckGameOver();
	int32 GetTribesInGame() const;

	UPROPERTY()
	TArray<TObjectPtr<ARTTribe>> Tribes;

	UPROPERTY()
	TArray<TObjectPtr<ARTSite>> Sites;

	int32 Turn = 0;
	float TurnTimer = 0.f;
	TArray<FString> Events;
	FString WinnerText;
};
