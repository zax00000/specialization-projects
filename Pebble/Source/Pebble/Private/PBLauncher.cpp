#include "PBLauncher.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

APBLauncher::APBLauncher()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Pivot = CreateDefaultSubobject<USceneComponent>(TEXT("Pivot"));
	Pivot->SetupAttachment(RootComponent);
	Muzzle = CreateDefaultSubobject<USceneComponent>(TEXT("Muzzle"));
	Muzzle->SetupAttachment(Pivot);
	GuideDots = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("GuideDots"));
	GuideDots->SetupAttachment(RootComponent);
	GuideDots->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
}

void APBLauncher::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateAimGuide();
}

void APBLauncher::AimAt(const FVector& Point)
{
	const FVector ToPoint = Point - GetActorLocation();
	SetAimAngle(FMath::RadiansToDegrees(FMath::Atan2(ToPoint.X, -ToPoint.Z)));
}

void APBLauncher::RotateAim(double DeltaDegrees)
{
	SetAimAngle(AimAngle + DeltaDegrees);
}

void APBLauncher::SetAimAngle(double Degrees)
{
	AimAngle = FMath::Clamp(Degrees, -MaxAimAngle, MaxAimAngle);
	// pitch -90 = barrel pointing down
	Pivot->SetRelativeRotation(FRotator(AimAngle - 90.0, 0.0, 0.0));
}

FVector APBLauncher::GetMuzzleLocation() const
{
	return Muzzle->GetComponentLocation();
}

FVector APBLauncher::GetLaunchVelocity() const
{
	return Pivot->GetForwardVector() * LaunchSpeed;
}

void APBLauncher::SetLoaded(bool bInLoaded)
{
	bLoaded = bInLoaded;
	if (!bLoaded)
	{
		GuideDots->ClearInstances();
	}
}

void APBLauncher::UpdateAimGuide()
{
	if (!bLoaded)
	{
		return;
	}

	// sphere the size of the ball along the throw arc, stops at the first hit
	FPredictProjectilePathParams Params(BallRadius, GetMuzzleLocation(), GetLaunchVelocity(), 2.5f, ECC_Visibility);
	Params.SimFrequency = 40.f;
	FPredictProjectilePathResult Result;
	UGameplayStatics::PredictProjectilePath(this, Params, Result);

	GuideDots->ClearInstances();
	for (int32 i = 1; i < Result.PathData.Num(); ++i)
	{
		const FTransform Dot(FRotator::ZeroRotator, Result.PathData[i].Location, FVector(AimDotScale));
		GuideDots->AddInstance(Dot, true);
	}
}