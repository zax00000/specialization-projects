#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FSHudWidget.generated.h"

class UFSSimPanel;
class UTextBlock;

// parent of WBP_HUD, the layout and all fixed texts are in the designer
UCLASS(Abstract)
class FAMILYSIM_API UFSHudWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UFSSimPanel> SimPanel0;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UFSSimPanel> SimPanel1;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UFSSimPanel> SimPanel2;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UFSSimPanel> SimPanel3;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> DayText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TimeText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> PausedText;
};
