#include "RTTribe.h"
#include "RTGameMode.h"
#include "RTPlanner.h"
#include "RTSite.h"

#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/World.h"

ARTTribe::ARTTribe()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Barracks = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Barracks"));
	Barracks->SetupAttachment(Root);

	SoldierSpot = CreateDefaultSubobject<USceneComponent>(TEXT("SoldierSpot"));
	SoldierSpot->SetupAttachment(Root);

	Label = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Label"));
	Label->SetupAttachment(Root);
}

void ARTTribe::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	Label->SetText(FText::FromString(TribeName));
}

void ARTTribe::BeginPlay()
{
	Super::BeginPlay();

	State.Set(ERTStat::Food, StartFood);
	State.Set(ERTStat::Wood, StartWood);

	Barracks->SetHiddenInGame(true, true);
}

void ARTTribe::TakeTurn(int32 Turn)
{
	// 1. sense: the numbers that come from the world
	Sense();

	// 2. the goal, utility AI
	const ERTGoal NewGoal = ChooseGoal();

	// 3. a new plan (GOAP) when the goal changes, the plan is done, or its next step can't be done or paid for
	FString Reason;
	if (NewGoal != Goal)
	{
		Reason = TEXT("new goal");
	}
	else if (Plan.Num() == 0)
	{
		Reason = TEXT("plan done");
	}
	else if (!Actions[Plan[0]].CanRun(State))
	{
		Reason = Actions[Plan[0]].Name + TEXT(" not possible");
	}
	else if (Actions[Plan[0]].GetTurnsToAfford(State, MaxWaitTurns) < 0)
	{
		Reason = Actions[Plan[0]].Name + TEXT(" too expensive");
	}

	Goal = NewGoal;
	if (!Reason.IsEmpty())
	{
		Plan = FRTPlanner::MakePlan(State, GetGoalConditions(Goal), Actions, MaxWaitTurns, MaxExploredStates);
		ReplanText = FString::Printf(TEXT("turn %d, %s"), Turn, *Reason);
	}

	// 4. the next step when there is money for it, otherwise save up
	if (Plan.Num() == 0)
	{
		LastAction = TEXT("Wait (no plan)");
	}
	else if (!Actions[Plan[0]].CanAfford(State))
	{
		LastAction = TEXT("Saving up for ") + Actions[Plan[0]].Name;
	}
	else
	{
		const FRTAction Action = Actions[Plan[0]];
		Plan.RemoveAt(0);
		Action.Pay(State);
		RunAction(Action, Turn);
		LastAction = Action.Name;
	}

	// 5. end of the turn: the income comes in
	State.EndTurn();
}

void ARTTribe::Sense()
{
	const ARTGameMode* GameMode = GetWorld()->GetAuthGameMode<ARTGameMode>();
	int32 FreeLand = 0;
	int32 FoodIncome = HallFood;
	int32 WoodIncome = HallWood;
	for (const ARTSite* Site : GameMode->GetSites())
	{
		if (!Site->GetTribe())
		{
			FreeLand++;
		}
		if (Site->GetTribe() == this)
		{
			FoodIncome += Site->GetFoodYield();
			WoodIncome += Site->GetWoodYield();
		}
	}

	const int32 Villages = GetVillages();
	const int32 Farms = State.Get(ERTStat::Farms);
	const int32 Mills = State.Get(ERTStat::Mills);
	const int32 Soldiers = State.Get(ERTStat::Soldiers);

	State.Set(ERTStat::Villages, Villages);
	State.Set(ERTStat::FreeLand, FreeLand);
	State.Set(ERTStat::Fields, Villages - Farms - Mills);
	State.Set(ERTStat::FoodIncome, FoodIncome + Farms * FoodPerFarm - Soldiers * SoldierUpkeep);
	State.Set(ERTStat::WoodIncome, WoodIncome + Mills * WoodPerMill);
	State.Set(ERTStat::ArmyLead, Soldiers - GetEnemy()->GetStat(ERTStat::Soldiers));
	State.Set(ERTStat::VillagesTaken, 0);
}

ERTGoal ARTTribe::ChooseGoal()
{
	const ARTGameMode* GameMode = GetWorld()->GetAuthGameMode<ARTGameMode>();
	const int32 FreeLand = State.Get(ERTStat::FreeLand);
	const float Soldiers = State.Get(ERTStat::Soldiers);
	const float EnemySoldiers = GetEnemy()->GetStat(ERTStat::Soldiers);

	// my share of all soldiers, a half when both armies are the same size (0 against 0 too)
	const float Share = (Soldiers + 1.f) / (Soldiers + EnemySoldiers + 2.f);

	// utility: the more free land, the more it wants to expand. The stronger the enemy, the more it wants an army.
	// The stronger itself, the more it wants to attack. The weights are the personality.
	ExpandScore = ExpandWeight * FreeLand / GameMode->GetSites().Num();
	ArmyScore = ArmyWeight * (1.f - Share);
	AttackScore = AttackWeight * Share;

	if (Goal == ERTGoal::Expand)
	{
		ExpandScore += GoalBonus;
	}
	else if (Goal == ERTGoal::Army)
	{
		ArmyScore += GoalBonus;
	}
	else
	{
		AttackScore += GoalBonus;
	}

	// a goal that is reached already or can't be reached isn't worth anything
	if (FRTPlanner::GetUnmet(State, GetGoalConditions(ERTGoal::Army)) == 0)
	{
		ArmyScore = 0.f;
	}
	if (FreeLand == 0)
	{
		ExpandScore = 0.f;
	}

	if (ExpandScore >= ArmyScore && ExpandScore >= AttackScore)
	{
		return ERTGoal::Expand;
	}
	if (ArmyScore >= AttackScore)
	{
		return ERTGoal::Army;
	}
	return ERTGoal::Attack;
}

TArray<FRTCondition> ARTTribe::GetGoalConditions(ERTGoal WhichGoal) const
{
	TArray<FRTCondition> Conditions;
	if (WhichGoal == ERTGoal::Expand)
	{
		Conditions.Add(FRTCondition::AtLeast(ERTStat::Villages, State.Get(ERTStat::Villages) + 1));
	}
	else if (WhichGoal == ERTGoal::Army)
	{
		Conditions.Add(FRTCondition::AtLeast(ERTStat::ArmyLead, 1));
		Conditions.Add(FRTCondition::AtLeast(ERTStat::Soldiers, MinArmy));
	}
	else
	{
		Conditions.Add(FRTCondition::AtLeast(ERTStat::VillagesTaken, 1));
	}
	return Conditions;
}

void ARTTribe::RunAction(const FRTAction& Action, int32 Turn)
{
	// the income effects are only what the planner expects, the real income is sensed next turn
	for (const FRTEffect& Effect : Action.Effects)
	{
		if (Effect.Stat != ERTStat::FoodIncome && Effect.Stat != ERTStat::WoodIncome)
		{
			State.Add(Effect.Stat, Effect.Amount);
		}
	}

	ARTGameMode* GameMode = GetWorld()->GetAuthGameMode<ARTGameMode>();
	switch (Action.Type)
	{
	case ERTActionType::BuildVillage:
		FindBestFreeSite()->SetTribe(this);
		GameMode->AddEvent(FString::Printf(TEXT("Turn %d: %s built a village"), Turn, *TribeName));
		break;
	case ERTActionType::BuildBarracks:
		Barracks->SetHiddenInGame(false, true);
		GameMode->AddEvent(FString::Printf(TEXT("Turn %d: %s built barracks"), Turn, *TribeName));
		break;
	case ERTActionType::TrainSoldier:
		UpdateSoldierActors();
		break;
	case ERTActionType::Attack:
		AttackEnemy(Turn);
		break;
	default:
		// a farm or a mill only changes the numbers
		break;
	}
}

void ARTTribe::AttackEnemy(int32 Turn)
{
	ARTTribe* Enemy = GetEnemy();

	// all defenders fall, and as many attackers plus one
	const int32 EnemyLost = Enemy->GetStat(ERTStat::Soldiers);
	const int32 Lost = EnemyLost + 1;
	Enemy->SetSoldiers(0);
	SetSoldiers(State.Get(ERTStat::Soldiers) - Lost);

	FindClosestVillage(Enemy)->SetTribe(this);

	ARTGameMode* GameMode = GetWorld()->GetAuthGameMode<ARTGameMode>();
	GameMode->AddEvent(FString::Printf(TEXT("Turn %d: %s took a village from %s, soldiers lost: %s %d, %s %d"),
		Turn, *TribeName, *Enemy->GetTribeName(), *TribeName, Lost, *Enemy->GetTribeName(), EnemyLost));
}

void ARTTribe::SetSoldiers(int32 NewSoldiers)
{
	State.Set(ERTStat::Soldiers, NewSoldiers);
	UpdateSoldierActors();
}

void ARTTribe::UpdateSoldierActors()
{
	if (!SoldierClass)
	{
		return;
	}

	while (SoldierActors.Num() < State.Get(ERTStat::Soldiers))
	{
		const int32 Row = SoldierActors.Num() / SoldiersPerRow;
		const int32 Column = SoldierActors.Num() % SoldiersPerRow;
		const FVector Location = SoldierSpot->GetComponentLocation()
			+ SoldierSpot->GetForwardVector() * Row * SoldierSpacing
			+ SoldierSpot->GetRightVector() * Column * SoldierSpacing;

		AActor* Soldier = GetWorld()->SpawnActor<AActor>(SoldierClass, Location, SoldierSpot->GetComponentRotation());
		Soldier->FindComponentByClass<UStaticMeshComponent>()->SetMaterial(0, TribeMaterial);
		SoldierActors.Add(Soldier);
	}
	while (SoldierActors.Num() > State.Get(ERTStat::Soldiers))
	{
		SoldierActors.Last()->Destroy();
		SoldierActors.RemoveAt(SoldierActors.Num() - 1);
	}
}

int32 ARTTribe::GetVillages() const
{
	const ARTGameMode* GameMode = GetWorld()->GetAuthGameMode<ARTGameMode>();
	int32 Villages = 0;
	for (const ARTSite* Site : GameMode->GetSites())
	{
		if (Site->GetTribe() == this)
		{
			Villages++;
		}
	}
	return Villages;
}

ARTTribe* ARTTribe::GetEnemy() const
{
	const ARTGameMode* GameMode = GetWorld()->GetAuthGameMode<ARTGameMode>();
	for (ARTTribe* Tribe : GameMode->GetTribes())
	{
		if (Tribe != this && Tribe->GetVillages() > 0)
		{
			return Tribe;
		}
	}
	return nullptr;
}

ARTSite* ARTTribe::FindBestFreeSite() const
{
	const ARTGameMode* GameMode = GetWorld()->GetAuthGameMode<ARTGameMode>();
	ARTSite* Best = nullptr;
	float BestScore = 0.f;
	for (ARTSite* Site : GameMode->GetSites())
	{
		if (Site->GetTribe())
		{
			continue;
		}

		// what the village would give, less for sites far away
		const float Meters = GetDistanceTo(Site) / 100.f;
		const float Score = (Site->GetFoodYield() * FoodWeight + Site->GetWoodYield() * WoodWeight) / (1.f + Meters * DistanceWeight);
		if (!Best || Score > BestScore)
		{
			Best = Site;
			BestScore = Score;
		}
	}
	return Best;
}

ARTSite* ARTTribe::FindClosestVillage(const ARTTribe* VillageOwner) const
{
	const ARTGameMode* GameMode = GetWorld()->GetAuthGameMode<ARTGameMode>();
	ARTSite* Closest = nullptr;
	for (ARTSite* Site : GameMode->GetSites())
	{
		if (Site->GetTribe() != VillageOwner)
		{
			continue;
		}
		if (!Closest || GetDistanceTo(Site) < GetDistanceTo(Closest))
		{
			Closest = Site;
		}
	}
	return Closest;
}

FString ARTTribe::GetGoalName() const
{
	switch (Goal)
	{
	case ERTGoal::Expand:
		return TEXT("Expand");
	case ERTGoal::Army:
		return TEXT("Build an army");
	default:
		return TEXT("Attack");
	}
}

FString ARTTribe::GetPlanText() const
{
	TArray<FString> Steps;
	for (int32 Index : Plan)
	{
		Steps.Add(Actions[Index].Name);
	}
	return FString::Join(Steps, TEXT("\n"));
}
