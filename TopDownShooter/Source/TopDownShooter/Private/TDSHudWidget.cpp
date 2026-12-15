#include "TDSHudWidget.h"
#include "TDSGameMode.h"
#include "TDSHero.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"

void UTDSHudWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const ATDSHero* Hero = Cast<ATDSHero>(GetOwningPlayerPawn());
	if (Hero)
	{
		HealthBar->SetPercent(Hero->GetHealth() / Hero->GetMaxHealth());
		HealthText->SetText(FText::AsNumber(FMath::CeilToInt(Hero->GetHealth())));
		WeaponText->SetText(FText::FromString(Hero->GetWeaponName()));
	}

	const ATDSGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDSGameMode>();
	if (!GameMode)
	{
		return;
	}

	EnemiesText->SetText(FText::AsNumber(GameMode->GetEnemiesLeft()));

	const ETDSPlayState State = GameMode->GetPlayState();
	if (State == ETDSPlayState::Won)
	{
		ResultPanel->SetVisibility(ESlateVisibility::Visible);
		ResultTitleText->SetText(FText::FromString(TEXT("ALL ZOMBIES DEAD!")));
		ResultHintText->SetText(FText::FromString(TEXT("Enter: play again")));
	}
	else if (State == ETDSPlayState::Lost)
	{
		ResultPanel->SetVisibility(ESlateVisibility::Visible);
		ResultTitleText->SetText(FText::FromString(TEXT("YOU DIED")));
		ResultHintText->SetText(FText::FromString(TEXT("Enter: try again")));
	}
	else
	{
		ResultPanel->SetVisibility(ESlateVisibility::Collapsed);
	}
}
