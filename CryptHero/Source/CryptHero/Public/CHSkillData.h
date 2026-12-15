#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CHTypes.h"
#include "CHSkillData.generated.h"

class ACHProjectile;

// what a skill does, the same for everyone who has it (Content/Data, DA_Firebolt, DA_WarCry).
// The rank and the cooldown of one character are in FCHSkill.
UCLASS(BlueprintType)
class CRYPTHERO_API UCHSkillData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Skill")
	FString SkillName;

	UPROPERTY(EditAnywhere, Category = "Skill")
	float ManaCost = 5.f;

	// seconds before it can be used again
	UPROPERTY(EditAnywhere, Category = "Skill")
	float Cooldown = 1.f;

	// a skill with a projectile damages enemies, a skill without one buffs the caster
	UPROPERTY(EditAnywhere, Category = "Attack")
	TSubclassOf<ACHProjectile> ProjectileClass;

	// damage = BaseDamage + DamagePerRank * (rank - 1) + the scaling stat * ScalingPerPoint
	UPROPERTY(EditAnywhere, Category = "Attack")
	float BaseDamage = 0.f;

	UPROPERTY(EditAnywhere, Category = "Attack")
	float DamagePerRank = 0.f;

	UPROPERTY(EditAnywhere, Category = "Attack")
	ECHStat ScalingStat = ECHStat::Magic;

	UPROPERTY(EditAnywhere, Category = "Attack")
	float ScalingPerPoint = 0.f;

	UPROPERTY(EditAnywhere, Category = "Buff")
	TArray<FCHModifier> Buff;

	// how long the buff lasts, in seconds
	UPROPERTY(EditAnywhere, Category = "Buff")
	float BuffDuration = 8.f;
};
