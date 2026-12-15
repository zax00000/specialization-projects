#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CHEnemy.generated.h"

class UCHItemData;
class UTextRenderComponent;

// a simple enemy: walks to the hero when it is close and hits it, comes back a while after it dies.
// Meshes and numbers are in the Blueprints (BP_Skeleton, BP_Brute).
UCLASS(Abstract)
class CRYPTHERO_API ACHEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	ACHEnemy();

	virtual void Tick(float DeltaSeconds) override;
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	float GetArmor() const { return Armor; }
	bool IsDead() const { return Life <= 0.f; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	FString EnemyName;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	float MaxLife = 20.f;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	float Damage = 4.f;

	// in percent, the hero's armor class is taken away from it
	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	float ToHit = 50.f;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	float Armor = 0.f;

	// the hero gets it for the kill
	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	int32 Experience = 25;

	// it starts walking to the hero when the hero is this close, in cm
	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	float AggroRange = 900.f;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	float AttackRange = 130.f;

	// seconds between two attacks
	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	float AttackInterval = 1.2f;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	float RespawnSeconds = 10.f;

	// when it dies, one of these items may go straight into the hero's bag
	UPROPERTY(EditDefaultsOnly, Category = "Loot")
	TArray<TObjectPtr<UCHItemData>> Loot;

	UPROPERTY(EditDefaultsOnly, Category = "Loot", meta = (ClampMin = "0", ClampMax = "1"))
	float LootChance = 0.5f;

	// the name and the life above the enemy
	UPROPERTY(VisibleAnywhere, Category = "Enemy")
	TObjectPtr<UTextRenderComponent> Label;

private:
	void Die();
	void Respawn();
	void UpdateLabel();

	float Life = 0.f;
	FVector StartLocation;
	double LastAttackTime = -100.0;
	FTimerHandle RespawnTimer;
};
