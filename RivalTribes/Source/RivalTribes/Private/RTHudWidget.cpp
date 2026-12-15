#include "RTHudWidget.h"
#include "RTGameMode.h"
#include "RTTribe.h"
#include "RTTribePanel.h"

#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

void URTHudWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const ARTGameMode* GameMode = GetWorld()->GetAuthGameMode<ARTGameMode>();
	if (!GameMode)
	{
		return;
	}

	TurnText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), GameMode->GetTurn(), GameMode->GetMaxTurns())));
	EventText->SetText(FText::FromString(GameMode->GetEventText()));

	if (GameMode->GetWinnerText().IsEmpty())
	{
		WinnerBox->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		WinnerBox->SetVisibility(ESlateVisibility::Visible);
		WinnerText->SetText(FText::FromString(GameMode->GetWinnerText()));
	}

	if (UGameplayStatics::IsGamePaused(this))
	{
		PausedText->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		PausedText->SetVisibility(ESlateVisibility::Collapsed);
	}

	const TArray<TObjectPtr<ARTTribe>>& Tribes = GameMode->GetTribes();
	if (Tribes.Num() >= 2)
	{
		TribePanel0->ShowTribe(Tribes[0]);
		TribePanel1->ShowTribe(Tribes[1]);
	}
}
