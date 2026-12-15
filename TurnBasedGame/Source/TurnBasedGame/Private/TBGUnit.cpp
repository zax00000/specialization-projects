#include "TBGUnit.h"
#include "TBGGameMode.h"
#include "TBGTile.h"

#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/World.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"

ATBGUnit::ATBGUnit()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);

	HealthText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("HealthText"));
	HealthText->SetupAttachment(Root);
}

void ATBGUnit::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// so the team color and the health are also right in the editor
	Health = MaxHealth;
	UpdateLook();
}

void ATBGUnit::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;
	UpdateLook();
}

void ATBGUnit::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// for the rules the unit is already on its tile, this only slides it there
	if (Tile)
	{
		SetActorLocation(FMath::VInterpConstantTo(GetActorLocation(), Tile->GetActorLocation(), DeltaSeconds, MoveSpeed));
	}
}

void ATBGUnit::PlaceOnTile(ATBGTile* NewTile)
{
	Tile = NewTile;
	SetActorLocation(Tile->GetActorLocation());
}

void ATBGUnit::MoveToTile(ATBGTile* NewTile)
{
	Tile = NewTile;
	bMoved = true;
	UpdateLook();
}

void ATBGUnit::Attack(ATBGUnit* Target)
{
	bAttacked = true;
	UpdateLook();
	UGameplayStatics::ApplyDamage(Target, AttackDamage, nullptr, this, UDamageType::StaticClass());
}

void ATBGUnit::ResetActions()
{
	bMoved = false;
	bAttacked = false;
	UpdateLook();
}

void ATBGUnit::UseAllActions()
{
	bMoved = true;
	bAttacked = true;
	UpdateLook();
}

float ATBGUnit::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float Damage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	Health = FMath::Max(Health - Damage, 0.f);
	UpdateLook();
	if (Health <= 0.f)
	{
		GetWorld()->GetAuthGameMode<ATBGGameMode>()->OnUnitKilled(this);
		Destroy();
	}
	return Damage;
}

void ATBGUnit::UpdateLook()
{
	UMaterialInterface* Material = BlueMaterial;
	if (Team == ETBGTeam::Red)
	{
		Material = RedMaterial;
	}
	if (bMoved && bAttacked)
	{
		Material = UsedMaterial;
	}
	Mesh->SetMaterial(0, Material);

	HealthText->SetText(FText::AsNumber(FMath::CeilToInt(Health)));
}
