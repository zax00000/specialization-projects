#include "PBPeg.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"

APBPeg::APBPeg()
{
	PrimaryActorTick.bCanEverTick = false;

	// separate root, so the mesh keeps its own rotation and size from the BP
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
}

void APBPeg::BeginPlay()
{
	Super::BeginPlay();
	UpdateMaterial();
}

void APBPeg::SetPegType(EPBPegType NewType)
{
	PegType = NewType;
	UpdateMaterial();
}

void APBPeg::Light()
{
	bLit = true;
	UpdateMaterial();
}

void APBPeg::UpdateMaterial()
{
	if (PegType == EPBPegType::Orange)
	{
		Mesh->SetMaterial(0, bLit ? OrangeLitMaterial : OrangeMaterial);
	}
	else
	{
		Mesh->SetMaterial(0, bLit ? BlueLitMaterial : BlueMaterial);
	}
}