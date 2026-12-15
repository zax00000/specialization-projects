#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TDSPlayerController.generated.h"

class ATDSHero;

UCLASS()
class TOPDOWNSHOOTER_API ATDSPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATDSPlayerController();

	virtual void PlayerTick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

private:
	void Move(ATDSHero* Hero);
	void Aim(ATDSHero* Hero);
};
