#pragma once

#include "CoreMinimal.h"
#include "FSTypes.generated.h"

UENUM(BlueprintType)
enum class EFSNeed : uint8
{
	Hunger,
	Energy,
	Fun,
	Social
};

// one thing a smart object advertises: which need it changes and by how much over one whole use
USTRUCT(BlueprintType)
struct FFSAdvertisement
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	EFSNeed Need = EFSNeed::Hunger;

	// can be negative, e.g. the computer costs energy
	UPROPERTY(EditAnywhere)
	float Gain = 0.f;
};

// one thing a sim can do with a smart object, e.g. "Sleep" or "Read a book" in the bed
USTRUCT(BlueprintType)
struct FFSInteraction
{
	GENERATED_BODY()

	// shown in the action queue
	UPROPERTY(EditAnywhere)
	FString DisplayName;

	// one use in game minutes, the advertised gains are spread over it
	UPROPERTY(EditAnywhere, meta = (ClampMin = "1"))
	float Duration = 30.f;

	UPROPERTY(EditAnywhere)
	TArray<FFSAdvertisement> Ads;
};
