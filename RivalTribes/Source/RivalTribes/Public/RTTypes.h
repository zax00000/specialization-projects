#pragma once

#include "CoreMinimal.h"
#include "RTTypes.generated.h"

// the numbers a tribe knows about itself, the planner works with them
UENUM(BlueprintType)
enum class ERTStat : uint8
{
	Food,
	Wood,
	FoodIncome,
	WoodIncome,
	Villages,
	FreeLand,
	// villages without a farm or a mill, each village has room for one
	Fields,
	Farms,
	Mills,
	Barracks,
	Soldiers,
	// my soldiers minus the enemy's soldiers
	ArmyLead,
	// only counted inside a plan
	VillagesTaken,
	// not a stat, the number of stats
	Count UMETA(Hidden)
};

// the long-term goals, utility AI picks one of them
UENUM()
enum class ERTGoal : uint8
{
	Expand,
	Army,
	Attack
};

UENUM(BlueprintType)
enum class ERTActionType : uint8
{
	BuildVillage,
	BuildFarm,
	BuildMill,
	BuildBarracks,
	TrainSoldier,
	Attack
};

// the world state: one number for every ERTStat, all 0 at the start
struct RIVALTRIBES_API FRTState
{
	FRTState();

	int32 Get(ERTStat Stat) const;
	void Set(ERTStat Stat, int32 Value);
	void Add(ERTStat Stat, int32 Amount);

	// the income comes in, food and wood never drop below 0
	void EndTurn();

	TArray<int32> Values;
};

// a stat between Min and Max, e.g. at least 1 free land
USTRUCT(BlueprintType)
struct FRTCondition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	ERTStat Stat = ERTStat::Food;

	UPROPERTY(EditAnywhere)
	int32 Min = MIN_int32;

	UPROPERTY(EditAnywhere)
	int32 Max = MAX_int32;

	bool IsMet(const FRTState& State) const;

	// how far the stat is from Min or Max, 0 when the condition is met
	int32 GetMissing(const FRTState& State) const;

	static FRTCondition AtLeast(ERTStat Stat, int32 Value);
};

USTRUCT(BlueprintType)
struct FRTEffect
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	ERTStat Stat = ERTStat::Food;

	UPROPERTY(EditAnywhere)
	int32 Amount = 0;
};

// one GOAP action: its price, what it needs and what it changes
USTRUCT(BlueprintType)
struct FRTAction
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	FString Name;

	UPROPERTY(EditAnywhere)
	ERTActionType Type = ERTActionType::BuildVillage;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "0"))
	int32 FoodPrice = 0;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "0"))
	int32 WoodPrice = 0;

	UPROPERTY(EditAnywhere)
	TArray<FRTCondition> Requires;

	UPROPERTY(EditAnywhere)
	TArray<FRTEffect> Effects;

	bool CanRun(const FRTState& State) const;
	bool CanAfford(const FRTState& State) const;
	void Pay(FRTState& State) const;
	void ApplyEffects(FRTState& State) const;

	// how many turns of income until it can be paid: 0 = now, -1 = not within MaxWaitTurns
	int32 GetTurnsToAfford(const FRTState& State, int32 MaxWaitTurns) const;

	// waits for the money, pays, applies the effects and ends the turn. Returns the turns it took, -1 = too long.
	int32 Simulate(FRTState& State, int32 MaxWaitTurns) const;
};
