#pragma once

#include "CoreMinimal.h"
#include "TDSCharacter.h"
#include "TDSEnemy.generated.h"

UCLASS(Abstract)
class TOPDOWNSHOOTER_API ATDSEnemy : public ATDSCharacter
{
	GENERATED_BODY()

public:
	ATDSEnemy();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void Die() override;

	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float AttackDamage = 10.f;

	// distance to the hero's center
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float AttackRange = 110.f;

	// seconds between attacks
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float AttackInterval = 1.f;

private:
	double LastAttackTime = -100.0;
};
