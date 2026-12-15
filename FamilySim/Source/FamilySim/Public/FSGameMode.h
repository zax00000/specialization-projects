#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FSGameMode.generated.h"

class AFSSim;
class AFSSmartObject;

UCLASS(Abstract)
class FAMILYSIM_API AFSGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AFSGameMode();

	virtual void Tick(float DeltaSeconds) override;

	const TArray<TObjectPtr<AFSSmartObject>>& GetSmartObjects() const { return SmartObjects; }
	const TArray<TObjectPtr<AFSSim>>& GetSims() const { return Sims; }
	float GetMinutesPerSecond() const { return MinutesPerSecond; }

	int32 GetDay() const;
	int32 GetHour() const;
	int32 GetMinute() const;

protected:
	virtual void BeginPlay() override;

	// game minutes per real second
	UPROPERTY(EditDefaultsOnly, Category = "Time")
	float MinutesPerSecond = 10.f;

	UPROPERTY(EditDefaultsOnly, Category = "Time")
	int32 StartHour = 8;

private:
	int32 GetClockMinutes() const;

	UPROPERTY()
	TArray<TObjectPtr<AFSSmartObject>> SmartObjects;

	UPROPERTY()
	TArray<TObjectPtr<AFSSim>> Sims;

	float Minutes = 0.f;
};
