#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RTPlayerController.generated.h"

// the tribes play by themselves, the player can only pause and quit
UCLASS()
class RIVALTRIBES_API ARTPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;
};
