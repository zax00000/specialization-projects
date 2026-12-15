#include "PBHudWidget.h"
#include "PBGameMode.h"

#include "Components/TextBlock.h"
#include "Engine/World.h"

void UPBHudWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const APBGameMode* GameMode = GetWorld()->GetAuthGameMode<APBGameMode>();
	if (!GameMode)
	{
		return;
	}

	LevelNameText->SetText(FText::FromString(GameMode->GetLevelName()));
	LevelText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), GameMode->GetLevelIndex() + 1, GameMode->GetLevelCount())));
	ScoreText->SetText(FText::AsNumber(GameMode->GetScore()));
	BallsText->SetText(FText::AsNumber(GameMode->GetBallsLeft()));
	OrangeText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), GameMode->GetOrangeLeft(), GameMode->GetOrangeTotal())));

	const EPBPlayState State = GameMode->GetPlayState();
	if (State == EPBPlayState::LevelWon)
	{
		ResultPanel->SetVisibility(ESlateVisibility::Visible);
		ResultTitleText->SetText(FText::FromString(TEXT("LEVEL CLEAR!")));
		ResultHintText->SetText(FText::FromString(TEXT("Enter: next level")));
	}
	else if (State == EPBPlayState::LevelLost)
	{
		ResultPanel->SetVisibility(ESlateVisibility::Visible);
		ResultTitleText->SetText(FText::FromString(TEXT("OUT OF BALLS")));
		ResultHintText->SetText(FText::FromString(TEXT("Enter: try again")));
	}
	else
	{
		ResultPanel->SetVisibility(ESlateVisibility::Collapsed);
	}
}