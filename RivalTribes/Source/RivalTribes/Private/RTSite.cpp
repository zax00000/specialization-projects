#include "RTSite.h"
#include "RTTerrain.h"
#include "RTTribe.h"

#include "Components/StaticMeshComponent.h"

ARTSite::ARTSite()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Plate = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Plate"));
	Plate->SetupAttachment(Root);

	House = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("House"));
	House->SetupAttachment(Root);
}

void ARTSite::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (Terrain)
	{
		Plate->SetMaterial(0, Terrain->PlateMaterial);
	}

	// so the start villages show in the editor too
	SetTribe(StartTribe);
}

void ARTSite::BeginPlay()
{
	Super::BeginPlay();

	SetTribe(StartTribe);
}

void ARTSite::SetTribe(ARTTribe* NewTribe)
{
	Tribe = NewTribe;

	House->SetVisibility(Tribe != nullptr, true);
	if (Tribe)
	{
		House->SetMaterial(0, Tribe->GetTribeMaterial());
	}
}

int32 ARTSite::GetFoodYield() const
{
	if (!Terrain)
	{
		return 0;
	}
	return Terrain->FoodYield;
}

int32 ARTSite::GetWoodYield() const
{
	if (!Terrain)
	{
		return 0;
	}
	return Terrain->WoodYield;
}
