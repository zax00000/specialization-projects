#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RTHudWidget.generated.h"

class URTTribePanel;
class UTextBlock;

// parent of WBP_HUD, the layout and all fixed texts are in the designer
UCLASS(Abstract)
class RIVALTRIBES_API URTHudWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<URTTribePanel> TribePanel0;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<URTTribePanel> TribePanel1;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TurnText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> EventText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WinnerText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> WinnerBox;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> PausedText;
};
