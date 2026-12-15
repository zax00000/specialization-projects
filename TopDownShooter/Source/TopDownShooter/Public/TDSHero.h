#pragma once

#include "CoreMinimal.h"
#include "TDSCharacter.h"
#include "TDSWeapon.h"
#include "TDSHero.generated.h"

// meshes, camera, walking speed and the first weapon are in BP_Hero
UCLASS(Abstract)
class TOPDOWNSHOOTER_API ATDSHero : public ATDSCharacter
{
	GENERATED_BODY()

public:
	ATDSHero();

	void Shoot();
	void SetWeapon(const FTDSWeapon& NewWeapon) { Weapon = NewWeapon; }
	FString GetWeaponName() const { return Weapon.Name; }
	FVector GetMuzzleLocation() const;

protected:
	virtual void Die() override;

	// the weapon the hero starts with, a weapon pickup replaces it
	UPROPERTY(EditDefaultsOnly, Category = "Shooting")
	FTDSWeapon Weapon;

private:
	UPROPERTY(VisibleAnywhere, Category = "Shooting")
	TObjectPtr<USceneComponent> Muzzle;

	double LastShotTime = -100.0;
};
