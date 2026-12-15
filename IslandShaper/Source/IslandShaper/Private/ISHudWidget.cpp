#include "ISHudWidget.h"
#include "ISPlayerController.h"

#include "Components/TextBlock.h"

void UISHudWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// the tool and the seed are written again every frame, so they are always up to date
	AISPlayerController* Controller = Cast<AISPlayerController>(GetOwningPlayer());
	if (Controller)
	{
		ToolText->SetText(FText::FromString(StaticEnum<EISTool>()->GetNameStringByValue((int64)Controller->GetTool())));
		SeedText->SetText(FText::FromString(FString::FromInt(Controller->GetSeed())));
	}
}
