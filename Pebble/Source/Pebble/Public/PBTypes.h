#pragma once

#include "CoreMinimal.h"
#include "PBTypes.generated.h"

UENUM(BlueprintType)
enum class EPBPegType : uint8
{
	Blue,
	Orange
};

UENUM()
enum class EPBPlayState : uint8
{
	Aiming,
	BallInPlay,
	LevelWon,
	LevelLost
};