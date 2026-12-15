#include "TDSCharacter.h"

void ATDSCharacter::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
}

float ATDSCharacter::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float Damage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (IsDead())
	{
		return 0.f;
	}

	Health = FMath::Max(Health - Damage, 0.f);
	if (IsDead())
	{
		Die();
	}
	return Damage;
}
