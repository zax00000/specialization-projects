#pragma once

#include "CoreMinimal.h"
#include "TDSWeapon.generated.h"

class ATDSBullet;

// all the numbers of a weapon, a different weapon is just different numbers in a Blueprint
USTRUCT(BlueprintType)
struct FTDSWeapon
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	FString Name;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ATDSBullet> BulletClass;

	UPROPERTY(EditAnywhere)
	float ShotsPerSecond = 6.f;

	UPROPERTY(EditAnywhere)
	int32 BulletsPerShot = 1;

	// every bullet flies up to this many degrees to the side
	UPROPERTY(EditAnywhere)
	float SpreadDegrees = 0.f;
};
