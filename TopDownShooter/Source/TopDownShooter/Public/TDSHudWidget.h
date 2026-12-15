#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDSHudWidget.generated.h"

class UProgressBar;
class UTextBlock;

// parent of WBP_HUD, the layout is done in the designer
UCLASS(Abstract)
class TOPDOWNSHOOTER_API UTDSHudWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> HealthText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> EnemiesText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WeaponText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> ResultPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ResultTitleText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ResultHintText;
};
