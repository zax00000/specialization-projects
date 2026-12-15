#include "CHEnemy.h"
#include "CHHero.h"
#include "CHInventoryComponent.h"
#include "CHStatsComponent.h"

#include "Components/TextRenderComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

ACHEnemy::ACHEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	// there is no AI controller, the enemy walks by itself in Tick
	GetCharacterMovement()->bRunPhysicsWithNoController = true;

	Label = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Label"));
	Label->SetupAttachment(RootComponent);
}

void ACHEnemy::BeginPlay()
{
	Super::BeginPlay();

	Life = MaxLife;
	StartLocation = GetActorLocation();
	UpdateLabel();
}

void ACHEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	ACHHero* Hero = Cast<ACHHero>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (IsDead() || !Hero || Hero->IsDead())
	{
		return;
	}

	FVector ToHero = Hero->GetActorLocation() - GetActorLocation();
	ToHero.Z = 0.f;
	if (ToHero.Size() > AggroRange)
	{
		return;
	}

	// straight at the hero, the movement component slides it along walls and other enemies
	AddMovementInput(ToHero.GetSafeNormal());

	const double Now = GetWorld()->GetTimeSeconds();
	if (ToHero.Size() <= AttackRange && Now - LastAttackTime >= AttackInterval)
	{
		LastAttackTime = Now;

		// the same rule as the hero's attack: ToHit minus the target's armor class
		const float Chance = FMath::Clamp(ToHit - Hero->GetStats()->GetStat(ECHStat::ArmorClass), 5.f, 95.f);
		if (FMath::FRand() * 100.f <= Chance)
		{
			UGameplayStatics::ApplyDamage(Hero, Damage * FMath::FRandRange(0.8f, 1.2f), nullptr, this, UDamageType::StaticClass());
		}
	}
}

float ACHEnemy::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (IsDead())
	{
		return 0.f;
	}

	const float Amount = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	Life = FMath::Max(Life - Amount, 0.f);
	UpdateLabel();
	if (IsDead())
	{
		Die();
	}
	return Amount;
}

void ACHEnemy::Die()
{
	ACHHero* Hero = Cast<ACHHero>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (Hero)
	{
		Hero->GetStats()->AddExperience(Experience);
		if (Loot.Num() > 0 && FMath::FRand() < LootChance)
		{
			Hero->GetInventory()->AddItem(Loot[FMath::RandRange(0, Loot.Num() - 1)]);
		}
	}

	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	GetWorldTimerManager().SetTimer(RespawnTimer, this, &ACHEnemy::Respawn, RespawnSeconds);
}

void ACHEnemy::Respawn()
{
	Life = MaxLife;
	SetActorLocation(StartLocation);
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
	UpdateLabel();
}

void ACHEnemy::UpdateLabel()
{
	Label->SetText(FText::FromString(FString::Printf(TEXT("%s %.0f/%.0f"), *EnemyName, FMath::CeilToFloat(Life), MaxLife)));
}
