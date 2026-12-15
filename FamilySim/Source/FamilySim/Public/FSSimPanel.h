#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FSSimPanel.generated.h"

class AFSSim;
class UProgressBar;
class UTextBlock;

// parent of WBP_SimPanel: one family member, its action queue and its needs
UCLASS(Abstract)
class FAMILYSIM_API UFSSimPanel : public UUserWidget
{
	GENERATED_BODY()

public:
	void ShowSim(const AFSSim* Sim);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NameText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ActionText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HungerBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> EnergyBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> FunBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> SocialBar;
};
