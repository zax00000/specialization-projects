#include "FSGameMode.h"
#include "FSSim.h"
#include "FSSmartObject.h"

#include "Kismet/GameplayStatics.h"

AFSGameMode::AFSGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AFSGameMode::BeginPlay()
{
	Super::BeginPlay();

	// the sims are smart objects too, so they are in both lists
	TArray<AActor*> Found;
	UGameplayStatics::GetAllActorsOfClass(this, AFSSmartObject::StaticClass(), Found);
	for (AActor* Actor : Found)
	{
		SmartObjects.Add(Cast<AFSSmartObject>(Actor));

		AFSSim* Sim = Cast<AFSSim>(Actor);
		if (Sim)
		{
			Sims.Add(Sim);
		}
	}
}

void AFSGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	Minutes += DeltaSeconds * MinutesPerSecond;
}

int32 AFSGameMode::GetClockMinutes() const
{
	return StartHour * 60 + FMath::FloorToInt(Minutes);
}

int32 AFSGameMode::GetDay() const
{
	return GetClockMinutes() / (24 * 60) + 1;
}

int32 AFSGameMode::GetHour() const
{
	return GetClockMinutes() / 60 % 24;
}

int32 AFSGameMode::GetMinute() const
{
	return GetClockMinutes() % 60;
}
