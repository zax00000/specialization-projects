#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TBGHudWidget.generated.h"

class UTextBlock;

// parent of WBP_HUD, the layout and all fixed texts are in the designer
UCLASS(Abstract)
class TURNBASEDGAME_API UTBGHudWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> BlueTurnText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> RedTurnText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> RoundText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> BlueUnitsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> RedUnitsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> SelectedPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> UnitNameText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> UnitHealthText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> UnitMoveText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> UnitAttackText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> BlueWinsPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> RedWinsPanel;

private:
	void ShowOnlyIf(UWidget* Widget, bool bShow);
	void UpdateSelectedUnit();
};
