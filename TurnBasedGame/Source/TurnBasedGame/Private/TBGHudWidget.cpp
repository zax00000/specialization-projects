#include "TBGHudWidget.h"
#include "TBGGameMode.h"
#include "TBGPlayerController.h"
#include "TBGUnit.h"

#include "Components/TextBlock.h"
#include "Engine/World.h"

void UTBGHudWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const ATBGGameMode* GameMode = GetWorld()->GetAuthGameMode<ATBGGameMode>();
	if (!GameMode)
	{
		return;
	}

	const bool bBlueTurn = GameMode->GetCurrentTeam() == ETBGTeam::Blue;
	ShowOnlyIf(BlueTurnText, bBlueTurn);
	ShowOnlyIf(RedTurnText, !bBlueTurn);

	RoundText->SetText(FText::AsNumber(GameMode->GetRound()));
	BlueUnitsText->SetText(FText::AsNumber(GameMode->CountUnits(ETBGTeam::Blue)));
	RedUnitsText->SetText(FText::AsNumber(GameMode->CountUnits(ETBGTeam::Red)));

	const bool bBlueWon = GameMode->IsGameOver() && GameMode->GetWinner() == ETBGTeam::Blue;
	const bool bRedWon = GameMode->IsGameOver() && GameMode->GetWinner() == ETBGTeam::Red;
	ShowOnlyIf(BlueWinsPanel, bBlueWon);
	ShowOnlyIf(RedWinsPanel, bRedWon);

	UpdateSelectedUnit();
}

void UTBGHudWidget::ShowOnlyIf(UWidget* Widget, bool bShow)
{
	if (bShow)
	{
		Widget->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		Widget->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UTBGHudWidget::UpdateSelectedUnit()
{
	const ATBGPlayerController* Controller = Cast<ATBGPlayerController>(GetOwningPlayer());
	const ATBGUnit* Unit = Controller->GetSelectedUnit();
	ShowOnlyIf(SelectedPanel, Unit != nullptr);
	if (!Unit)
	{
		return;
	}

	UnitNameText->SetText(FText::FromString(Unit->GetUnitName()));
	UnitHealthText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), FMath::CeilToInt(Unit->GetHealth()), FMath::CeilToInt(Unit->GetMaxHealth()))));

	if (Unit->CanMove())
	{
		UnitMoveText->SetText(FText::FromString(FString::Printf(TEXT("%d tiles"), Unit->GetMoveRange())));
	}
	else
	{
		UnitMoveText->SetText(FText::FromString(TEXT("used")));
	}

	if (Unit->CanAttack())
	{
		UnitAttackText->SetText(FText::FromString(FString::Printf(TEXT("%d damage, %d tiles"), FMath::CeilToInt(Unit->GetAttackDamage()), Unit->GetAttackRange())));
	}
	else
	{
		UnitAttackText->SetText(FText::FromString(TEXT("used")));
	}
}
