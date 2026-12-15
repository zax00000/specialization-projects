#include "RTTypes.h"

FRTState::FRTState()
{
	Values.Init(0, (int32)ERTStat::Count);
}

int32 FRTState::Get(ERTStat Stat) const
{
	return Values[(int32)Stat];
}

void FRTState::Set(ERTStat Stat, int32 Value)
{
	Values[(int32)Stat] = Value;
}

void FRTState::Add(ERTStat Stat, int32 Amount)
{
	Values[(int32)Stat] += Amount;
}

void FRTState::EndTurn()
{
	Set(ERTStat::Food, FMath::Max(0, Get(ERTStat::Food) + Get(ERTStat::FoodIncome)));
	Set(ERTStat::Wood, FMath::Max(0, Get(ERTStat::Wood) + Get(ERTStat::WoodIncome)));
}

bool FRTCondition::IsMet(const FRTState& State) const
{
	return GetMissing(State) == 0;
}

int32 FRTCondition::GetMissing(const FRTState& State) const
{
	const int32 Value = State.Get(Stat);
	if (Value < Min)
	{
		return Min - Value;
	}
	if (Value > Max)
	{
		return Value - Max;
	}
	return 0;
}

FRTCondition FRTCondition::AtLeast(ERTStat Stat, int32 Value)
{
	FRTCondition Condition;
	Condition.Stat = Stat;
	Condition.Min = Value;
	return Condition;
}

bool FRTAction::CanRun(const FRTState& State) const
{
	for (const FRTCondition& Condition : Requires)
	{
		if (!Condition.IsMet(State))
		{
			return false;
		}
	}
	return true;
}

bool FRTAction::CanAfford(const FRTState& State) const
{
	return State.Get(ERTStat::Food) >= FoodPrice && State.Get(ERTStat::Wood) >= WoodPrice;
}

void FRTAction::Pay(FRTState& State) const
{
	State.Add(ERTStat::Food, -FoodPrice);
	State.Add(ERTStat::Wood, -WoodPrice);
}

void FRTAction::ApplyEffects(FRTState& State) const
{
	for (const FRTEffect& Effect : Effects)
	{
		State.Add(Effect.Stat, Effect.Amount);
	}
}

int32 FRTAction::GetTurnsToAfford(const FRTState& State, int32 MaxWaitTurns) const
{
	FRTState Copy = State;
	for (int32 Turns = 0; Turns <= MaxWaitTurns; Turns++)
	{
		if (CanAfford(Copy))
		{
			return Turns;
		}
		Copy.EndTurn();
	}
	return -1;
}

int32 FRTAction::Simulate(FRTState& State, int32 MaxWaitTurns) const
{
	const int32 WaitTurns = GetTurnsToAfford(State, MaxWaitTurns);
	if (WaitTurns < 0)
	{
		return -1;
	}

	for (int32 Turn = 0; Turn < WaitTurns; Turn++)
	{
		State.EndTurn();
	}
	Pay(State);
	ApplyEffects(State);
	State.EndTurn();

	// the waiting turns and the turn of the action itself
	return WaitTurns + 1;
}
