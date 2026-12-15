#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ISHudWidget.generated.h"

class UTextBlock;

// parent of WBP_HUD. The list of keys and all fixed texts are in the designer,
// the code only writes the current tool and seed.
UCLASS(Abstract)
class ISLANDSHAPER_API UISHudWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ToolText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SeedText;
};
