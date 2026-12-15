#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CHHudWidget.generated.h"

class ACHHero;
class UCanvasPanel;
class UCHItemSlot;
class UProgressBar;
class UTextBlock;

// parent of WBP_HUD, the layout and all fixed texts are in the designer.
// It listens to the events of the hero, its stats and its inventory, and only then writes the new values.
UCLASS(Abstract)
class CRYPTHERO_API UCHHudWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> LifeBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LifeText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> ManaBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ManaText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ClassText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LevelText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ExperienceText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PointsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SkillName0;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SkillInfo0;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SkillState0;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SkillName1;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SkillInfo1;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SkillState1;

	// the bag cells and the items in the bag are made in code, because their number changes
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> BagCanvas;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> HandText;

	UPROPERTY(EditAnywhere, Category = "Bag")
	TSubclassOf<UCHItemSlot> SlotClass;

	// the size of one bag cell in pixels
	UPROPERTY(EditAnywhere, Category = "Bag")
	float CellSize = 44.f;

private:
	UFUNCTION()
	void ShowVitals();

	UFUNCTION()
	void ShowLevel();

	UFUNCTION()
	void ShowSkills();

	UFUNCTION()
	void MarkBagDirty();

	void ShowBag();

	void ShowSkill(int32 Index, UTextBlock* NameText, UTextBlock* InfoText, UTextBlock* StateText);
	UCHItemSlot* AddBagSlot(FIntPoint Cell, FIntPoint Size);

	UPROPERTY()
	TObjectPtr<ACHHero> Hero;

	UPROPERTY()
	TArray<TObjectPtr<UCHItemSlot>> ItemWidgets;

	// events + dirty flag: the inventory event only sets it, the bag is drawn again once in the next tick
	bool bBagDirty = false;
};
