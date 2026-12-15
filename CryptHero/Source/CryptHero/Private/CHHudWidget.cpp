#include "CHHudWidget.h"
#include "CHHero.h"
#include "CHInventoryComponent.h"
#include "CHItemSlot.h"
#include "CHSkillData.h"
#include "CHStatsComponent.h"

#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UCHHudWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Hero = Cast<ACHHero>(GetOwningPlayerPawn());
	if (!Hero)
	{
		return;
	}

	UCHStatsComponent* Stats = Hero->GetStats();
	Stats->OnVitalsChanged.AddDynamic(this, &UCHHudWidget::ShowVitals);
	Stats->OnLevelChanged.AddDynamic(this, &UCHHudWidget::ShowLevel);
	Hero->OnSkillsChanged.AddDynamic(this, &UCHHudWidget::ShowSkills);
	Hero->GetInventory()->OnInventoryChanged.AddDynamic(this, &UCHHudWidget::MarkBagDirty);

	// mana decides if a skill can be cast, so the skills are shown again when it changes
	Stats->OnVitalsChanged.AddDynamic(this, &UCHHudWidget::ShowSkills);

	// the empty cells of the bag, the items are put on top of them
	const FIntPoint BagSize = Hero->GetInventory()->GetBagSize();
	for (int32 Y = 0; Y < BagSize.Y; Y++)
	{
		for (int32 X = 0; X < BagSize.X; X++)
		{
			AddBagSlot(FIntPoint(X, Y), FIntPoint(1, 1));
		}
	}

	// the first values, after this only the events update the HUD
	ClassText->SetText(FText::FromString(Stats->GetClassName()));
	ShowVitals();
	ShowLevel();
	ShowSkills();
	ShowBag();
}

void UCHHudWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// the inventory can change several times in one frame, and a clicked item must not be removed during its own click
	if (bBagDirty)
	{
		bBagDirty = false;
		ShowBag();
	}
}

void UCHHudWidget::MarkBagDirty()
{
	bBagDirty = true;
}

void UCHHudWidget::ShowVitals()
{
	UCHStatsComponent* Stats = Hero->GetStats();
	const float MaxLife = Stats->GetStat(ECHStat::MaxLife);
	const float MaxMana = Stats->GetStat(ECHStat::MaxMana);

	LifeBar->SetPercent(Stats->GetLife() / MaxLife);
	ManaBar->SetPercent(Stats->GetMana() / MaxMana);
	// life is rounded up, so the hero never shows 0 while alive
	LifeText->SetText(FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), FMath::CeilToFloat(Stats->GetLife()), FMath::CeilToFloat(MaxLife))));
	// mana is rounded down, so a skill never looks affordable when it isn't
	ManaText->SetText(FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), FMath::FloorToFloat(Stats->GetMana()), FMath::FloorToFloat(MaxMana))));
}

void UCHHudWidget::ShowLevel()
{
	UCHStatsComponent* Stats = Hero->GetStats();
	LevelText->SetText(FText::FromString(FString::Printf(TEXT("Level %d"), Stats->GetLevel())));
	ExperienceText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), Stats->GetExperience(), Stats->GetExperienceForNextLevel())));
	PointsText->SetText(FText::AsNumber(Stats->GetStatPoints()));
}

void UCHHudWidget::ShowSkills()
{
	ShowSkill(0, SkillName0, SkillInfo0, SkillState0);
	ShowSkill(1, SkillName1, SkillInfo1, SkillState1);
}

void UCHHudWidget::ShowSkill(int32 Index, UTextBlock* NameText, UTextBlock* InfoText, UTextBlock* StateText)
{
	if (!Hero->GetSkills().IsValidIndex(Index))
	{
		return;
	}

	const UCHSkillData* Data = Hero->GetSkills()[Index].Data;
	NameText->SetText(FText::FromString(Data->SkillName));
	InfoText->SetText(FText::FromString(FString::Printf(TEXT("%.0f mana, %.1f s"), Data->ManaCost, Data->Cooldown)));

	const FString Problem = Hero->GetCastProblem(Index);
	if (Problem.IsEmpty())
	{
		StateText->SetText(FText::FromString(TEXT("ready")));
	}
	else
	{
		StateText->SetText(FText::FromString(Problem));
	}
}

void UCHHudWidget::ShowBag()
{
	// the item widgets are made again every time, the empty cells stay
	for (UCHItemSlot* Widget : ItemWidgets)
	{
		Widget->RemoveFromParent();
	}
	ItemWidgets.Empty();

	UCHInventoryComponent* Inventory = Hero->GetInventory();
	for (const FCHBagItem& Item : Inventory->GetBagItems())
	{
		UCHItemSlot* Widget = AddBagSlot(Item.Cell, Item.Data->Size);
		Widget->ShowItem(Item.Data);
		ItemWidgets.Add(Widget);
	}

	if (Inventory->GetHandItem())
	{
		HandText->SetText(FText::FromString(Inventory->GetHandItem()->ItemName));
	}
	else
	{
		HandText->SetText(FText::GetEmpty());
	}
}

UCHItemSlot* UCHHudWidget::AddBagSlot(FIntPoint Cell, FIntPoint Size)
{
	UCHItemSlot* Widget = CreateWidget<UCHItemSlot>(this, SlotClass);
	Widget->Cell = Cell;
	UCanvasPanelSlot* CanvasSlot = BagCanvas->AddChildToCanvas(Widget);
	CanvasSlot->SetPosition(FVector2D(Cell) * CellSize);
	CanvasSlot->SetSize(FVector2D(Size) * CellSize);
	return Widget;
}
