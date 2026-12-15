#include "TDSWeaponPickup.h"
#include "TDSHero.h"

bool ATDSWeaponPickup::GiveTo(ATDSHero* Hero)
{
	Hero->SetWeapon(Weapon);
	return true;
}
