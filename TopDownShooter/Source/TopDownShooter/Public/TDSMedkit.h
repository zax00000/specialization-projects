#pragma once

#include "CoreMinimal.h"
#include "TDSPickup.h"
#include "TDSMedkit.generated.h"

UCLASS(Abstract)
class TOPDOWNSHOOTER_API ATDSMedkit : public ATDSPickup
{
	GENERATED_BODY()

protected:
	virtual bool GiveTo(ATDSHero* Hero) override;

	UPROPERTY(EditDefaultsOnly, Category = "Pickup")
	float HealAmount = 50.f;
};
