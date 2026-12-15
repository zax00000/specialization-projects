#include "RTTribePanel.h"
#include "RTTribe.h"

#include "Components/TextBlock.h"

void URTTribePanel::NativePreConstruct()
{
	Super::NativePreConstruct();

	NameText->SetColorAndOpacity(NameColor);
}

void URTTribePanel::ShowTribe(const ARTTribe* Tribe)
{
	NameText->SetText(FText::FromString(Tribe->GetTribeName()));
	PersonalityText->SetText(FText::FromString(Tribe->GetPersonality()));

	FoodText->SetText(FText::FromString(FString::Printf(TEXT("%d  (%+d)"), Tribe->GetStat(ERTStat::Food), Tribe->GetStat(ERTStat::FoodIncome))));
	WoodText->SetText(FText::FromString(FString::Printf(TEXT("%d  (%+d)"), Tribe->GetStat(ERTStat::Wood), Tribe->GetStat(ERTStat::WoodIncome))));
	VillagesText->SetText(FText::AsNumber(Tribe->GetVillages()));
	SoldiersText->SetText(FText::AsNumber(Tribe->GetStat(ERTStat::Soldiers)));
	FarmsText->SetText(FText::AsNumber(Tribe->GetStat(ERTStat::Farms)));
	MillsText->SetText(FText::AsNumber(Tribe->GetStat(ERTStat::Mills)));
	if (Tribe->GetStat(ERTStat::Barracks) > 0)
	{
		BarracksText->SetText(FText::FromString(TEXT("yes")));
	}
	else
	{
		BarracksText->SetText(FText::FromString(TEXT("no")));
	}

	GoalText->SetText(FText::FromString(Tribe->GetGoalName()));
	ExpandScoreText->SetText(FText::FromString(FString::Printf(TEXT("%.2f"), Tribe->GetExpandScore())));
	ArmyScoreText->SetText(FText::FromString(FString::Printf(TEXT("%.2f"), Tribe->GetArmyScore())));
	AttackScoreText->SetText(FText::FromString(FString::Printf(TEXT("%.2f"), Tribe->GetAttackScore())));

	LastActionText->SetText(FText::FromString(Tribe->GetLastAction()));
	PlanText->SetText(FText::FromString(Tribe->GetPlanText()));
	ReplanText->SetText(FText::FromString(Tribe->GetReplanText()));
}
