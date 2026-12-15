#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PBPlayerController.generated.h"

class APBLauncher;

UCLASS()
class PEBBLE_API APBPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	APBPlayerController();

	virtual void BeginPlay() override;
	virtual void PlayerTick(float DeltaTime) override;

private:
	void Aim(APBLauncher* Launcher, float DeltaTime);

	FVector2D LastMousePosition = FVector2D::ZeroVector;
};