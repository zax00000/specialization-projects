#include "RTPlanner.h"

TArray<int32> FRTPlanner::MakePlan(const FRTState& Start, const TArray<FRTCondition>& Goal, const TArray<FRTAction>& Actions,
	int32 MaxWaitTurns, int32 MaxExploredStates)
{
	TArray<FNode> Open;
	TArray<TArray<int32>> Closed;

	FNode First;
	First.State = Start;
	Open.Add(First);

	while (Open.Num() > 0)
	{
		// the open node with the lowest F = G + H is looked at next
		// F: the total estimated cost to reach the goal, G: the actual cost to reach this state, H: the heuristic estimate of the cost to reach the goal
		int32 Best = 0;
		for (int32 Index = 1; Index < Open.Num(); Index++)
		{
			const int32 F = Open[Index].Turns + GetUnmet(Open[Index].State, Goal);
			const int32 BestF = Open[Best].Turns + GetUnmet(Open[Best].State, Goal);
			if (F < BestF)
			{
				Best = Index;
			}
		}
		const FNode Node = Open[Best];
		Open.RemoveAt(Best);

		if (GetUnmet(Node.State, Goal) == 0)
		{
			return Node.Steps;
		}

		if (Closed.Contains(Node.State.Values))
		{
			continue;
		}
		Closed.Add(Node.State.Values);

		// the numbers make a lot of states, so the search gives up at some point
		if (Closed.Num() > MaxExploredStates)
		{
			break;
		}

		for (int32 Index = 0; Index < Actions.Num(); Index++)
		{
			if (!Actions[Index].CanRun(Node.State))
			{
				continue;
			}

			FNode Next;
			Next.State = Node.State;
			const int32 Turns = Actions[Index].Simulate(Next.State, MaxWaitTurns);
			if (Turns < 0)
			{
				continue;
			}
			Next.Steps = Node.Steps;
			Next.Steps.Add(Index);
			Next.Turns = Node.Turns + Turns;
			Open.Add(Next);
		}
	}

	return TArray<int32>();
}

int32 FRTPlanner::GetUnmet(const FRTState& State, const TArray<FRTCondition>& Goal)
{
	int32 Missing = 0;
	for (const FRTCondition& Condition : Goal)
	{
		Missing += Condition.GetMissing(State);
	}
	return Missing;
}
