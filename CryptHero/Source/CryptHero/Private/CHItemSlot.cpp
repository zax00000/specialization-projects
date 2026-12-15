#include "CHItemSlot.h"
#include "CHHero.h"
#include "CHInventoryComponent.h"
#include "CHItemData.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UCHItemSlot::NativeConstruct()
{
	Super::NativeConstruct();

	ACHHero* Hero = Cast<ACHHero>(GetOwningPlayerPawn());
	if (!Hero)
	{
		return;
	}

	Inventory = Hero->GetInventory();
	SlotButton->OnClicked.AddDynamic(this, &UCHItemSlot::HandleClicked);
	if (Kind != ECHSlotKind::Bag)
	{
		Inventory->OnInventoryChanged.AddDynamic(this, &UCHItemSlot::ShowSlotItem);
		ShowSlotItem();
	}
}

void UCHItemSlot::ShowItem(UCHItemData* Item)
{
	if (Item)
	{
		NameText->SetText(FText::FromString(Item->ItemName));
		SlotButton->SetBackgroundColor(Item->Color);
		SlotButton->SetToolTipText(FText::FromString(Item->GetTooltip()));
	}
	else
	{
		NameText->SetText(FText::GetEmpty());
		SlotButton->SetBackgroundColor(EmptyColor);
		SlotButton->SetToolTipText(FText::GetEmpty());
	}
}

void UCHItemSlot::ShowSlotItem()
{
	if (Kind == ECHSlotKind::Equipment)
	{
		ShowItem(Inventory->GetEquipped((ECHItemType)Index));
	}
	else
	{
		ShowItem(Inventory->GetBeltItem(Index));
	}
}

void UCHItemSlot::HandleClicked()
{
	switch (Kind)
	{
	case ECHSlotKind::Bag:
		Inventory->ClickBag(Cell);
		break;
	case ECHSlotKind::Equipment:
		Inventory->ClickEquipment((ECHItemType)Index);
		break;
	case ECHSlotKind::Belt:
		Inventory->ClickBelt(Index);
		break;
	}
}
