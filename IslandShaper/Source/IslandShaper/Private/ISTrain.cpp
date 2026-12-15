#include "ISTrain.h"

AISTrain::AISTrain()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;
}

void AISTrain::SetTrack(const FISTrack& NewTrack)
{
	Track = NewTrack;
	Distance = FMath::Clamp(Distance, 0.f, Track.Length);
	SetActorHiddenInGame(Track.Points.Num() < 2);
	if (Track.Points.Num() >= 2)
	{
		PlaceOnTrack();
	}
}

void AISTrain::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Track.Points.Num() < 2)
	{
		return;
	}

	if (WaitTime > 0.f)
	{
		WaitTime -= DeltaTime;
		// loaded, back to the other station
		if (WaitTime <= 0.f)
		{
			Direction = -Direction;
		}
	}
	else
	{
		Distance += Speed * Direction * DeltaTime;
		// arrived at a station
		if (Distance <= 0.f || Distance >= Track.Length)
		{
			Distance = FMath::Clamp(Distance, 0.f, Track.Length);
			WaitTime = LoadTime;
		}
	}
	PlaceOnTrack();
}

void AISTrain::PlaceOnTrack()
{
	FVector Location;
	FVector Forward;
	Track.GetPose(Distance, Location, Forward);
	// the train faces the way it goes
	SetActorLocationAndRotation(Location, (Forward * Direction).Rotation());
}
