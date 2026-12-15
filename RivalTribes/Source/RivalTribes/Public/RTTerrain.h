#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RTTerrain.generated.h"

// one kind of land. Made as data assets in Content/Data (DA_Plains, DA_Forest, ...).
UCLASS(BlueprintType)
class RIVALTRIBES_API URTTerrain : public UDataAsset
{
	GENERATED_BODY()

public:
	// what a village on this land gives every turn
	UPROPERTY(EditAnywhere, Category = "Terrain")
	int32 FoodYield = 0;

	UPROPERTY(EditAnywhere, Category = "Terrain")
	int32 WoodYield = 0;

	UPROPERTY(EditAnywhere, Category = "Terrain")
	TObjectPtr<UMaterialInterface> PlateMaterial;
};
