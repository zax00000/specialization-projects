#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TBGPlayerController.generated.h"

class ATBGGameMode;
class ATBGTile;
class ATBGUnit;

UCLASS()
class TURNBASEDGAME_API ATBGPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATBGPlayerController();

	virtual void PlayerTick(float DeltaTime) override;

	ATBGUnit* GetSelectedUnit() const { return SelectedUnit; }

protected:
	virtual void BeginPlay() override;

private:
	ATBGTile* GetTileUnderMouse() const;
	void SelectUnit(ATBGGameMode* GameMode);
	void UseSelectedUnit(ATBGGameMode* GameMode);

	UPROPERTY()
	TObjectPtr<ATBGUnit> SelectedUnit;
};
