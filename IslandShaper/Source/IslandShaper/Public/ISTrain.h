#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ISTrack.h"
#include "ISTrain.generated.h"

// a train that goes back and forth on one track and loads goods for a while at both ends.
// Its look is in BP_Train, the front of the train is +X.
UCLASS(Abstract)
class ISLANDSHAPER_API AISTrain : public AActor
{
	GENERATED_BODY()

public:
	AISTrain();

	virtual void Tick(float DeltaTime) override;

	// a new or changed track, the train stays as far along as it was when it can.
	// A train without a track is hidden.
	void SetTrack(const FISTrack& NewTrack);

protected:
	UPROPERTY(VisibleAnywhere, Category = "Train")
	TObjectPtr<USceneComponent> Root;

	// cm per second
	UPROPERTY(EditDefaultsOnly, Category = "Train")
	float Speed = 400.f;

	// seconds at a station
	UPROPERTY(EditDefaultsOnly, Category = "Train")
	float LoadTime = 2.f;

private:
	void PlaceOnTrack();

	FISTrack Track;
	float Distance = 0.f;
	// 1 goes to the end of the track, -1 back to the start
	float Direction = 1.f;
	// time left at the station
	float WaitTime = 0.f;
};
