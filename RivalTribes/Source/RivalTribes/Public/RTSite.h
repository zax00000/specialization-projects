#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RTSite.generated.h"

class ARTTribe;
class URTTerrain;

// a place for a village, free or owned by a tribe
UCLASS(Abstract)
class RIVALTRIBES_API ARTSite : public AActor
{
	GENERATED_BODY()

public:
	ARTSite();

	ARTTribe* GetTribe() const { return Tribe; }
	void SetTribe(ARTTribe* NewTribe);

	int32 GetFoodYield() const;
	int32 GetWoodYield() const;

protected:
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(EditAnywhere, Category = "Site")
	TObjectPtr<URTTerrain> Terrain;

	// set on the first village of each tribe in the level
	UPROPERTY(EditInstanceOnly, Category = "Site")
	TObjectPtr<ARTTribe> StartTribe;

	UPROPERTY(VisibleAnywhere, Category = "Site")
	TObjectPtr<UStaticMeshComponent> Plate;

	// only shown while a tribe owns the site, in the tribe's color
	UPROPERTY(VisibleAnywhere, Category = "Site")
	TObjectPtr<UStaticMeshComponent> House;

private:
	UPROPERTY(VisibleAnywhere, Category = "Site")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY()
	TObjectPtr<ARTTribe> Tribe;
};
