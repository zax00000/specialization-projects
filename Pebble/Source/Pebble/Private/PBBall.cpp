#include "PBBall.h"
#include "PBGameMode.h"
#include "PBPeg.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/World.h"

APBBall::APBBall()
{
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
	Mesh->SetCollisionProfileName(UCollisionProfile::PhysicsActor_ProfileName);
	Mesh->SetSimulatePhysics(true);
	// keep the ball on the board
	Mesh->BodyInstance.DOFMode = EDOFMode::XZPlane;
	// so a fast ball doesn't go through thin bricks
	Mesh->BodyInstance.bUseCCD = true;
	Mesh->SetNotifyRigidBodyCollision(true);
	Mesh->SetGenerateOverlapEvents(true);
}

void APBBall::BeginPlay()
{
	Super::BeginPlay();
	Mesh->OnComponentHit.AddDynamic(this, &APBBall::HandleHit);
}

void APBBall::Launch(const FVector& Velocity)
{
	Mesh->SetPhysicsLinearVelocity(Velocity);
}

void APBBall::WakeUp()
{
	Mesh->WakeRigidBody();
}

void APBBall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (GetVelocity().Size() < 25.0)
	{
		StuckTime += DeltaTime;
	}
	else
	{
		StuckTime = 0.f;
	}

	// fell out at the bottom
	if (GetActorLocation().Z < -60.0)
	{
		GetWorld()->GetAuthGameMode<APBGameMode>()->OnBallLost(this);
	}
}

void APBBall::HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit)
{
	APBPeg* Peg = Cast<APBPeg>(OtherActor);
	if (Peg)
	{
		GetWorld()->GetAuthGameMode<APBGameMode>()->OnBallHitPeg(Peg);
	}
}