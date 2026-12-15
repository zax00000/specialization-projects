#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RTTypes.h"
#include "RTTribe.generated.h"

class ARTSite;
class UTextRenderComponent;

// one AI player. Every turn utility AI picks the long-term goal, the GOAP planner makes a plan for it
// when needed, and the tribe does the next step of the plan or saves up for it.
UCLASS(Abstract)
class RIVALTRIBES_API ARTTribe : public AActor
{
	GENERATED_BODY()

public:
	ARTTribe();

	void TakeTurn(int32 Turn);
	void SetSoldiers(int32 NewSoldiers);
	int32 GetVillages() const;
	int32 GetStat(ERTStat Stat) const { return State.Get(Stat); }

	FString GetTribeName() const { return TribeName; }
	FString GetPersonality() const { return Personality; }
	UMaterialInterface* GetTribeMaterial() const { return TribeMaterial; }
	float GetExpandScore() const { return ExpandScore; }
	float GetArmyScore() const { return ArmyScore; }
	float GetAttackScore() const { return AttackScore; }
	FString GetLastAction() const { return LastAction; }
	FString GetReplanText() const { return ReplanText; }
	FString GetGoalName() const;
	FString GetPlanText() const;

protected:
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(EditAnywhere, Category = "Tribe")
	FString TribeName;

	UPROPERTY(EditAnywhere, Category = "Tribe")
	FString Personality;

	// color of its villages and soldiers
	UPROPERTY(EditAnywhere, Category = "Tribe")
	TObjectPtr<UMaterialInterface> TribeMaterial;

	// the personality: how much the tribe wants each goal
	UPROPERTY(EditAnywhere, Category = "Tribe")
	float ExpandWeight = 1.f;

	UPROPERTY(EditAnywhere, Category = "Tribe")
	float ArmyWeight = 1.f;

	UPROPERTY(EditAnywhere, Category = "Tribe")
	float AttackWeight = 1.f;

	UPROPERTY(EditAnywhere, Category = "Economy")
	int32 StartFood = 5;

	UPROPERTY(EditAnywhere, Category = "Economy")
	int32 StartWood = 2;

	// what the capital gives every turn
	UPROPERTY(EditDefaultsOnly, Category = "Economy")
	int32 HallFood = 2;

	UPROPERTY(EditDefaultsOnly, Category = "Economy")
	int32 HallWood = 1;

	UPROPERTY(EditDefaultsOnly, Category = "Economy")
	int32 FoodPerFarm = 2;

	UPROPERTY(EditDefaultsOnly, Category = "Economy")
	int32 WoodPerMill = 2;

	UPROPERTY(EditDefaultsOnly, Category = "Economy")
	int32 SoldierUpkeep = 1;

	// the Army goal wants at least this many soldiers
	UPROPERTY(EditDefaultsOnly, Category = "Utility")
	int32 MinArmy = 3;

	// added to the score of the current goal, so close scores don't change the goal every turn
	UPROPERTY(EditDefaultsOnly, Category = "Utility")
	float GoalBonus = 0.1f;

	// how a free site is scored for a new village, like SiteScore in the lecture
	UPROPERTY(EditDefaultsOnly, Category = "Utility")
	float FoodWeight = 2.f;

	UPROPERTY(EditDefaultsOnly, Category = "Utility")
	float WoodWeight = 1.8f;

	// the score is divided by 1 + meters * this
	UPROPERTY(EditDefaultsOnly, Category = "Utility")
	float DistanceWeight = 0.1f;

	UPROPERTY(EditDefaultsOnly, Category = "GOAP")
	TArray<FRTAction> Actions;

	// the planner skips an action it can't pay for within this many turns
	UPROPERTY(EditDefaultsOnly, Category = "GOAP")
	int32 MaxWaitTurns = 20;

	// and gives up after looking at this many states
	UPROPERTY(EditDefaultsOnly, Category = "GOAP")
	int32 MaxExploredStates = 500;

	UPROPERTY(EditDefaultsOnly, Category = "Soldiers")
	TSubclassOf<AActor> SoldierClass;

	UPROPERTY(EditDefaultsOnly, Category = "Soldiers")
	float SoldierSpacing = 60.f;

	UPROPERTY(EditDefaultsOnly, Category = "Soldiers")
	int32 SoldiersPerRow = 8;

	// hidden until it is built
	UPROPERTY(VisibleAnywhere, Category = "Tribe")
	TObjectPtr<UStaticMeshComponent> Barracks;

	// where the first soldier stands, rows go along its forward and right
	UPROPERTY(VisibleAnywhere, Category = "Tribe")
	TObjectPtr<USceneComponent> SoldierSpot;

	UPROPERTY(VisibleAnywhere, Category = "Tribe")
	TObjectPtr<UTextRenderComponent> Label;

private:
	void Sense();
	ERTGoal ChooseGoal();
	TArray<FRTCondition> GetGoalConditions(ERTGoal WhichGoal) const;
	void RunAction(const FRTAction& Action, int32 Turn);
	void AttackEnemy(int32 Turn);
	void UpdateSoldierActors();
	ARTTribe* GetEnemy() const;
	ARTSite* FindBestFreeSite() const;
	ARTSite* FindClosestVillage(const ARTTribe* VillageOwner) const;

	UPROPERTY(VisibleAnywhere, Category = "Tribe")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY()
	TArray<TObjectPtr<AActor>> SoldierActors;

	// food, wood, incomes, buildings and soldiers, the planner starts from it
	FRTState State;

	ERTGoal Goal = ERTGoal::Expand;
	float ExpandScore = 0.f;
	float ArmyScore = 0.f;
	float AttackScore = 0.f;

	// indexes into Actions, the first one is done next
	TArray<int32> Plan;

	FString LastAction;
	FString ReplanText;
};
