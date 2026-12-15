#include "FSSimPanel.h"
#include "FSSim.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UFSSimPanel::ShowSim(const AFSSim* Sim)
{
	NameText->SetText(FText::FromString(Sim->GetObjectName()));
	ActionText->SetText(FText::FromString(Sim->GetActionText()));

	HungerBar->SetPercent(Sim->GetNeed(EFSNeed::Hunger) / 100.f);
	EnergyBar->SetPercent(Sim->GetNeed(EFSNeed::Energy) / 100.f);
	FunBar->SetPercent(Sim->GetNeed(EFSNeed::Fun) / 100.f);
	SocialBar->SetPercent(Sim->GetNeed(EFSNeed::Social) / 100.f);
}
