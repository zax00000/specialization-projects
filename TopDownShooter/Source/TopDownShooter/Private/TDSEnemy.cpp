#include "TDSEnemy.h"
#include "TDSGameMode.h"

#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"

ATDSEnemy::ATDSEnemy()
{
	// there is no AI controller, the enemy walks by itself in Tick
	GetCharacterMovement()->bRunPhysicsWithNoController = true;
}

void ATDSEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	ATDSCharacter* Hero = Cast<ATDSCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!Hero || Hero->IsDead())
	{
		return;
	}

	// straight at the hero, the movement component slides it along walls and other enemies
	const FVector ToHero = Hero->GetActorLocation() - GetActorLocation();
	AddMovementInput(ToHero.GetSafeNormal());

	const double Now = GetWorld()->GetTimeSeconds();
	if (ToHero.Size() <= AttackRange && Now - LastAttackTime >= AttackInterval)
	{
		LastAttackTime = Now;
		UGameplayStatics::ApplyDamage(Hero, AttackDamage, nullptr, this, UDamageType::StaticClass());
	}
}

void ATDSEnemy::Die()
{
	GetWorld()->GetAuthGameMode<ATDSGameMode>()->OnEnemyKilled();
	Destroy();
}
