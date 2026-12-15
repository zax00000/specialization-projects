#include "FSHudWidget.h"
#include "FSGameMode.h"
#include "FSSim.h"
#include "FSSimPanel.h"

#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

void UFSHudWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const AFSGameMode* GameMode = GetWorld()->GetAuthGameMode<AFSGameMode>();
	if (!GameMode)
	{
		return;
	}

	DayText->SetText(FText::AsNumber(GameMode->GetDay()));
	TimeText->SetText(FText::FromString(FString::Printf(TEXT("%02d:%02d"), GameMode->GetHour(), GameMode->GetMinute())));

	if (UGameplayStatics::IsGamePaused(this))
	{
		PausedText->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		PausedText->SetVisibility(ESlateVisibility::Collapsed);
	}

	const TObjectPtr<UFSSimPanel> Panels[] = { SimPanel0, SimPanel1, SimPanel2, SimPanel3 };
	const TArray<TObjectPtr<AFSSim>>& Sims = GameMode->GetSims();
	for (int32 Index = 0; Index < 4; Index++)
	{
		if (Index < Sims.Num())
		{
			Panels[Index]->SetVisibility(ESlateVisibility::Visible);
			Panels[Index]->ShowSim(Sims[Index]);
		}
		else
		{
			Panels[Index]->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}
