#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CHPlayerController.generated.h"

class UUserWidget;

// WASD walks, the hero faces the mouse, left mouse button attacks, Q and E cast the skills, 1 to 4 drink potions
UCLASS()
class CRYPTHERO_API ACHPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ACHPlayerController();

	virtual void PlayerTick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	TSubclassOf<UUserWidget> HudClass;

	// one key for each skill of the hero, in the same order
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TArray<FKey> SkillKeys;

	// one key for each belt slot
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TArray<FKey> BeltKeys;

private:
	void UpdateMousePoint(const FVector& HeroLocation);

	// the point under the mouse at the hero's height, it stays the same while the mouse is outside the window
	FVector MousePoint = FVector::ZeroVector;
};
