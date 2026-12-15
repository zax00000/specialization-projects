#pragma once

#include "CoreMinimal.h"
#include "CHTypes.generated.h"

UENUM(BlueprintType)
enum class ECHStat : uint8
{
	// primary stats
	Strength,
	Dexterity,
	Vitality,
	Magic,
	// derived stats, calculated from the primary ones
	MaxLife,
	MaxMana,
	Damage,
	ArmorClass,
	ToHit,
	// not a stat, the number of stats
	Count UMETA(Hidden)
};

// value = (base + all Flat) * (1 + all PercentAdd together) * (1 + each PercentMult)
UENUM(BlueprintType)
enum class ECHModifierType : uint8
{
	Flat,
	PercentAdd,
	PercentMult
};

// a change of one stat from an item, a buff or a stat point. Percents are written as 25 = 25 %.
// It remembers who added it, so that one can take exactly its own modifiers away again.
USTRUCT(BlueprintType)
struct FCHModifier
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	ECHStat Stat = ECHStat::Strength;

	UPROPERTY(EditAnywhere)
	ECHModifierType Type = ECHModifierType::Flat;

	UPROPERTY(EditAnywhere)
	float Value = 0.f;

	// the item, skill or stats component that added it
	UPROPERTY()
	TObjectPtr<UObject> Source;

	// seconds until it runs out, 0 = until its source removes it
	float TimeLeft = 0.f;
};
