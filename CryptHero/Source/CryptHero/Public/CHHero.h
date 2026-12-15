#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CHHero.generated.h"

class UCHInventoryComponent;
class UCHSkillData;
class UCHStatsComponent;

// a skill of the hero: the shared data, plus the rank and cooldown of this hero
USTRUCT(BlueprintType)
struct FCHSkill
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	TObjectPtr<UCHSkillData> Data;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "1"))
	int32 Rank = 1;

	// seconds until it can be used again
	float CooldownLeft = 0.f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FCHHeroEvent);

// the player's character. Meshes, camera, walking speed, class, skills and start items are set in BP_Hero.
UCLASS(Abstract)
class CRYPTHERO_API ACHHero : public ACharacter
{
	GENERATED_BODY()

public:
	ACHHero();

	virtual void Tick(float DeltaSeconds) override;
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	void Attack();

	// projectiles fly where the hero faces
	void CastSkill(int32 Index);

	// why the skill can't be cast now, empty when it can
	FString GetCastProblem(int32 Index) const;

	bool IsDead() const;
	UCHStatsComponent* GetStats() const { return Stats; }
	UCHInventoryComponent* GetInventory() const { return Inventory; }
	const TArray<FCHSkill>& GetSkills() const { return Skills; }

	// a skill was cast or is ready again
	UPROPERTY(BlueprintAssignable)
	FCHHeroEvent OnSkillsChanged;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Hero")
	TObjectPtr<UCHStatsComponent> Stats;

	UPROPERTY(VisibleAnywhere, Category = "Hero")
	TObjectPtr<UCHInventoryComponent> Inventory;

	// the keys for them are in CHPlayerController
	UPROPERTY(EditDefaultsOnly, Category = "Hero")
	TArray<FCHSkill> Skills;

	// melee attack with the left mouse button, in cm
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float AttackRange = 170.f;

	// seconds between two attacks
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float AttackInterval = 0.6f;

private:
	double LastAttackTime = -100.0;
};
