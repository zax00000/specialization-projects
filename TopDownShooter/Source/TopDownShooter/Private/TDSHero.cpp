#include "TDSHero.h"
#include "TDSBullet.h"
#include "TDSGameMode.h"

#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"

ATDSHero::ATDSHero()
{
	Muzzle = CreateDefaultSubobject<USceneComponent>(TEXT("Muzzle"));
	Muzzle->SetupAttachment(RootComponent);
}

void ATDSHero::Shoot()
{
	const double Now = GetWorld()->GetTimeSeconds();
	if (!Weapon.BulletClass || Now - LastShotTime < 1.0 / Weapon.ShotsPerSecond)
	{
		return;
	}
	LastShotTime = Now;

	for (int32 i = 0; i < Weapon.BulletsPerShot; i++)
	{
		FRotator Direction = GetActorRotation();
		Direction.Yaw += FMath::FRandRange(-Weapon.SpreadDegrees, Weapon.SpreadDegrees);
		GetWorld()->SpawnActor<ATDSBullet>(Weapon.BulletClass, Muzzle->GetComponentLocation(), Direction);
	}
}

FVector ATDSHero::GetMuzzleLocation() const
{
	return Muzzle->GetComponentLocation();
}

void ATDSHero::Die()
{
	GetWorld()->GetAuthGameMode<ATDSGameMode>()->OnHeroKilled();

	// the actor stays because the camera is on it, only the body disappears
	GetCharacterMovement()->DisableMovement();
	SetActorEnableCollision(false);
	SetActorHiddenInGame(true);
}
