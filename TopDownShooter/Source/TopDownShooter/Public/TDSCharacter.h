#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TDSCharacter.generated.h"

// health, damage and death, the same for the hero and the enemies
UCLASS(Abstract)
class TOPDOWNSHOOTER_API ATDSCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	void Heal(float Amount) { Health = FMath::Min(Health + Amount, MaxHealth); }

	float GetHealth() const { return Health; }
	float GetMaxHealth() const { return MaxHealth; }
	bool IsDead() const { return Health <= 0.f; }

protected:
	virtual void BeginPlay() override;

	virtual void Die() {}

	UPROPERTY(EditDefaultsOnly, Category = "Health")
	float MaxHealth = 100.f;

private:
	float Health = 0.f;
};
