#include "CHStatRow.h"
#include "CHHero.h"
#include "CHStatsComponent.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UCHStatRow::NativePreConstruct()
{
	Super::NativePreConstruct();

	NameText->SetText(StatName);
}

void UCHStatRow::NativeConstruct()
{
	Super::NativeConstruct();

	ACHHero* Hero = Cast<ACHHero>(GetOwningPlayerPawn());
	if (!Hero)
	{
		return;
	}

	Stats = Hero->GetStats();
	Stats->OnStatChanged.AddDynamic(this, &UCHStatRow::HandleStatChanged);
	Stats->OnLevelChanged.AddDynamic(this, &UCHStatRow::ShowPlusButton);
	PlusButton->OnClicked.AddDynamic(this, &UCHStatRow::SpendPoint);

	ShowValue();
	ShowPlusButton();
}

void UCHStatRow::HandleStatChanged(ECHStat ChangedStat)
{
	if (ChangedStat == Stat)
	{
		ShowValue();
	}
}

void UCHStatRow::ShowValue()
{
	// derived stats can have fractions, e.g. damage 8.75 with War Cry
	FNumberFormattingOptions Format;
	Format.MaximumFractionalDigits = 2;
	ValueText->SetText(FText::AsNumber(Stats->GetStat(Stat), &Format));
}

void UCHStatRow::ShowPlusButton()
{
	// Hidden and not Collapsed, so the rows stay the same width
	if (UCHStatsComponent::IsPrimary(Stat) && Stats->GetStatPoints() > 0)
	{
		PlusButton->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		PlusButton->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UCHStatRow::SpendPoint()
{
	Stats->SpendStatPoint(Stat);
}
