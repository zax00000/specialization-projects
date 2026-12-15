#include "CHHero.h"
#include "CHEnemy.h"
#include "CHInventoryComponent.h"
#include "CHProjectile.h"
#include "CHSkillData.h"
#include "CHStatsComponent.h"

#include "Engine/World.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"

ACHHero::ACHHero()
{
	PrimaryActorTick.bCanEverTick = true;

	Stats = CreateDefaultSubobject<UCHStatsComponent>(TEXT("Stats"));
	Inventory = CreateDefaultSubobject<UCHInventoryComponent>(TEXT("Inventory"));
}

void ACHHero::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	for (FCHSkill& Skill : Skills)
	{
		if (Skill.CooldownLeft > 0.f)
		{
			Skill.CooldownLeft -= DeltaSeconds;
			if (Skill.CooldownLeft <= 0.f)
			{
				Skill.CooldownLeft = 0.f;
				OnSkillsChanged.Broadcast();
			}
		}
	}
}

void ACHHero::Attack()
{
	const double Now = GetWorld()->GetTimeSeconds();
	if (Now - LastAttackTime < AttackInterval)
	{
		return;
	}
	LastAttackTime = Now;

	// the closest living enemy in front of the hero and within reach
	ACHEnemy* Target = nullptr;
	float TargetDistance = AttackRange;
	TArray<AActor*> Enemies;
	UGameplayStatics::GetAllActorsOfClass(this, ACHEnemy::StaticClass(), Enemies);
	for (AActor* Actor : Enemies)
	{
		ACHEnemy* Enemy = Cast<ACHEnemy>(Actor);
		const FVector ToEnemy = Enemy->GetActorLocation() - GetActorLocation();
		const bool bInFront = FVector::DotProduct(ToEnemy.GetSafeNormal2D(), GetActorForwardVector()) > 0.5f;
		if (!Enemy->IsDead() && bInFront && ToEnemy.Size2D() <= TargetDistance)
		{
			Target = Enemy;
			TargetDistance = ToEnemy.Size2D();
		}
	}
	if (!Target)
	{
		return;
	}

	// two rolls: does it hit (ToHit minus the enemy's armor, 5 to 95 %), then how much damage
	const float Chance = FMath::Clamp(Stats->GetStat(ECHStat::ToHit) - Target->GetArmor(), 5.f, 95.f);
	if (FMath::FRand() * 100.f <= Chance)
	{
		const float Damage = Stats->GetStat(ECHStat::Damage) * FMath::FRandRange(0.8f, 1.2f);
		UGameplayStatics::ApplyDamage(Target, Damage, GetController(), this, UDamageType::StaticClass());
	}
}

FString ACHHero::GetCastProblem(int32 Index) const
{
	const FCHSkill& Skill = Skills[Index];
	if (Skill.CooldownLeft > 0.f)
	{
		return Skill.Data->SkillName + TEXT(" is not ready");
	}
	if (Stats->GetMana() < Skill.Data->ManaCost)
	{
		return TEXT("Not enough mana");
	}
	return FString();
}

void ACHHero::CastSkill(int32 Index)
{
	if (!Skills.IsValidIndex(Index) || !GetCastProblem(Index).IsEmpty())
	{
		return;
	}

	FCHSkill& Skill = Skills[Index];
	Stats->ChangeMana(-Skill.Data->ManaCost);
	Skill.CooldownLeft = Skill.Data->Cooldown;

	if (Skill.Data->ProjectileClass)
	{
		const FVector Start = GetActorLocation() + GetActorForwardVector() * 80.f;
		ACHProjectile* Projectile = GetWorld()->SpawnActor<ACHProjectile>(Skill.Data->ProjectileClass, Start, GetActorRotation());
		if (Projectile)
		{
			// scales with the rank and with a stat (Firebolt with Magic)
			const float Damage = Skill.Data->BaseDamage + Skill.Data->DamagePerRank * (Skill.Rank - 1)
				+ Stats->GetStat(Skill.Data->ScalingStat) * Skill.Data->ScalingPerPoint;
			Projectile->SetDamage(Damage);
		}
	}
	else
	{
		// a buff is timed modifiers with the skill as their source, casting it again starts the time again instead of stacking
		Stats->RemoveModifiers(Skill.Data);
		for (FCHModifier Modifier : Skill.Data->Buff)
		{
			Modifier.Source = Skill.Data;
			Modifier.TimeLeft = Skill.Data->BuffDuration;
			Stats->AddModifier(Modifier);
		}
	}
	OnSkillsChanged.Broadcast();
}

float ACHHero::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (IsDead())
	{
		return 0.f;
	}

	const float Damage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	Stats->ChangeLife(-Damage);
	if (IsDead())
	{
		// the level starts again
		UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
	}
	return Damage;
}

bool ACHHero::IsDead() const
{
	return Stats->GetLife() <= 0.f;
}
