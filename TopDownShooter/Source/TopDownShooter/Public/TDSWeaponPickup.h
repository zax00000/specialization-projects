#pragma once

#include "CoreMinimal.h"
#include "TDSPickup.h"
#include "TDSWeapon.h"
#include "TDSWeaponPickup.generated.h"

UCLASS(Abstract)
class TOPDOWNSHOOTER_API ATDSWeaponPickup : public ATDSPickup
{
	GENERATED_BODY()

protected:
	virtual bool GiveTo(ATDSHero* Hero) override;

	UPROPERTY(EditDefaultsOnly, Category = "Pickup")
	FTDSWeapon Weapon;
};
