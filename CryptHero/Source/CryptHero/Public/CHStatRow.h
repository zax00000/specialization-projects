#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CHTypes.h"
#include "CHStatRow.generated.h"

class UButton;
class UCHStatsComponent;
class UTextBlock;

// parent of WBP_StatRow: one stat of the hero. It listens to that stat's changes itself.
// The + button spends a level-up point on a primary stat.
UCLASS(Abstract)
class CRYPTHERO_API UCHStatRow : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;

	// set on each row in WBP_HUD
	UPROPERTY(EditAnywhere, Category = "Stat")
	ECHStat Stat = ECHStat::Strength;

	UPROPERTY(EditAnywhere, Category = "Stat")
	FText StatName;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NameText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ValueText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> PlusButton;

private:
	UFUNCTION()
	void HandleStatChanged(ECHStat ChangedStat);

	UFUNCTION()
	void ShowPlusButton();

	UFUNCTION()
	void SpendPoint();

	void ShowValue();

	UPROPERTY()
	TObjectPtr<UCHStatsComponent> Stats;
};
