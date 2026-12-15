#include "PBBucket.h"
#include "PBBall.h"
#include "PBGameMode.h"

#include "Components/BoxComponent.h"
#include "Engine/World.h"

APBBucket::APBBucket()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	CatchZone = CreateDefaultSubobject<UBoxComponent>(TEXT("CatchZone"));
	CatchZone->SetupAttachment(RootComponent);
}

void APBBucket::BeginPlay()
{
	Super::BeginPlay();
	StartX = GetActorLocation().X;
	CatchZone->OnComponentBeginOverlap.AddDynamic(this, &APBBucket::HandleCatch);
}

void APBBucket::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const double Offset = GetActorLocation().X - StartX;
	if (Offset > MoveRange)
	{
		Direction = -1.0;
	}
	else if (Offset < -MoveRange)
	{
		Direction = 1.0;
	}

	// the rims aren't simulated, so the physics moves them as kinematic bodies and they push the ball
	AddActorWorldOffset(FVector(Direction * MoveSpeed * DeltaTime, 0.0, 0.0));
}

void APBBucket::HandleCatch(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	APBBall* Ball = Cast<APBBall>(OtherActor);
	if (Ball)
	{
		GetWorld()->GetAuthGameMode<APBGameMode>()->OnBallCaught(Ball);
	}
}