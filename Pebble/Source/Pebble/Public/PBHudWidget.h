#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PBHudWidget.generated.h"

class UTextBlock;

// parent of WBP_HUD, the layout is done in the designer
UCLASS(Abstract)
class PEBBLE_API UPBHudWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LevelNameText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LevelText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ScoreText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> BallsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> OrangeText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> ResultPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ResultTitleText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ResultHintText;
};