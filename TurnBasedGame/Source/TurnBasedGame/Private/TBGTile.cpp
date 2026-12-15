#include "TBGTile.h"

#include "Components/StaticMeshComponent.h"

ATBGTile::ATBGTile()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
}

void ATBGTile::SetState(ETBGTileState NewState)
{
	State = NewState;

	UMaterialInterface* Material = NormalMaterial;
	if (State == ETBGTileState::Selected)
	{
		Material = SelectedMaterial;
	}
	else if (State == ETBGTileState::Move)
	{
		Material = MoveMaterial;
	}
	else if (State == ETBGTileState::Attack)
	{
		Material = AttackMaterial;
	}
	Mesh->SetMaterial(0, Material);
}
