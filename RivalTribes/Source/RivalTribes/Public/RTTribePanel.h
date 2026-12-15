#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RTTribePanel.generated.h"

class ARTTribe;
class UTextBlock;

// parent of WBP_TribePanel: one tribe's resources, goal and plan
UCLASS(Abstract)
class RIVALTRIBES_API URTTribePanel : public UUserWidget
{
	GENERATED_BODY()

public:
	void ShowTribe(const ARTTribe* Tribe);

protected:
	virtual void NativePreConstruct() override;

	// set on each panel in WBP_HUD
	UPROPERTY(EditAnywhere, Category = "Panel")
	FSlateColor NameColor = FSlateColor(FLinearColor::White);

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NameText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PersonalityText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> FoodText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WoodText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> VillagesText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SoldiersText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> BarracksText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> FarmsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> MillsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GoalText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ExpandScoreText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ArmyScoreText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> AttackScoreText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LastActionText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PlanText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ReplanText;
};
