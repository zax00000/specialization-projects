#include "TDSMedkit.h"
#include "TDSHero.h"

bool ATDSMedkit::GiveTo(ATDSHero* Hero)
{
	// stays in the level while the hero doesn't need it
	if (Hero->GetHealth() >= Hero->GetMaxHealth())
	{
		return false;
	}

	Hero->Heal(HealAmount);
	return true;
}
