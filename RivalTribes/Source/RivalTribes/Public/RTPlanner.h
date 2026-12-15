#pragma once

#include "CoreMinimal.h"
#include "RTTypes.h"

// the GOAP planner: A* search from the start state to a state where all goal conditions are met.
// The cost of a plan is the number of turns it takes, waiting for the money included.
class RIVALTRIBES_API FRTPlanner
{
public:
	// the indexes of the actions to do, in order. Empty when there is no plan.
	static TArray<int32> MakePlan(const FRTState& Start, const TArray<FRTCondition>& Goal, const TArray<FRTAction>& Actions,
		int32 MaxWaitTurns, int32 MaxExploredStates);

	// H: how much is still missing to reach the goal
	static int32 GetUnmet(const FRTState& State, const TArray<FRTCondition>& Goal);

private:
	// a world state and the steps that lead to it from the start
	struct FNode
	{
		FRTState State;
		TArray<int32> Steps;

		// G, the turns the steps take
		int32 Turns = 0;
	};
};
