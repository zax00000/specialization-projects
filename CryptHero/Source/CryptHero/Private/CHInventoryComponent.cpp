#include "CHInventoryComponent.h"
#include "CHStatsComponent.h"

#include "GameFramework/Actor.h"

UCHInventoryComponent::UCHInventoryComponent()
{
	bWantsInitializeComponent = true;
}

void UCHInventoryComponent::InitializeComponent()
{
	Super::InitializeComponent();

	Equipped.SetNum(3);
	Belt.SetNum(BeltSlots);
	for (UCHItemData* Item : StartItems)
	{
		AddItem(Item);
	}
}

bool UCHInventoryComponent::AddItem(UCHItemData* Item)
{
	if (Item->Type == ECHItemType::Potion)
	{
		const int32 FreeSlot = Belt.Find(nullptr);
		if (FreeSlot != INDEX_NONE)
		{
			Belt[FreeSlot] = Item;
			OnInventoryChanged.Broadcast();
			return true;
		}
	}

	for (int32 Y = 0; Y < BagSize.Y; Y++)
	{
		for (int32 X = 0; X < BagSize.X; X++)
		{
			if (CanPlace(Item, FIntPoint(X, Y)))
			{
				PutInBag(Item, FIntPoint(X, Y));
				OnInventoryChanged.Broadcast();
				return true;
			}
		}
	}
	return false;
}

void UCHInventoryComponent::ClickBag(FIntPoint Cell)
{
	if (HandItem)
	{
		// the item from the hand goes down with its top left corner on the clicked cell,
		// moved in when it would stick out of the bag
		Cell.X = FMath::Min(Cell.X, BagSize.X - HandItem->Size.X);
		Cell.Y = FMath::Min(Cell.Y, BagSize.Y - HandItem->Size.Y);
		if (!CanPlace(HandItem, Cell))
		{
			return;
		}
		PutInBag(HandItem, Cell);
		HandItem = nullptr;
	}
	else
	{
		// the HUD sends the top left cell of a clicked item
		for (int32 Index = 0; Index < BagItems.Num(); Index++)
		{
			if (BagItems[Index].Cell == Cell)
			{
				HandItem = BagItems[Index].Data;
				BagItems.RemoveAt(Index);
				break;
			}
		}
	}
	OnInventoryChanged.Broadcast();
}

void UCHInventoryComponent::ClickEquipment(ECHItemType Slot)
{
	UCHStatsComponent* Stats = GetOwner()->FindComponentByClass<UCHStatsComponent>();

	// only an item for this slot, and only when the hero has enough of the required stat
	if (HandItem && (HandItem->Type != Slot || Stats->GetStat(HandItem->RequiredStat) < HandItem->RequiredValue))
	{
		return;
	}

	// the equipped item and the item in the hand swap places, both can be empty
	UCHItemData* OldItem = Equipped[(int32)Slot];
	if (OldItem)
	{
		Stats->RemoveModifiers(OldItem);
	}
	if (HandItem)
	{
		for (FCHModifier Modifier : HandItem->Modifiers)
		{
			Modifier.Source = HandItem;
			Stats->AddModifier(Modifier);
		}
	}
	Equipped[(int32)Slot] = HandItem;
	HandItem = OldItem;
	OnInventoryChanged.Broadcast();
}

void UCHInventoryComponent::ClickBelt(int32 Index)
{
	// only potions go to the belt
	if (HandItem && HandItem->Type != ECHItemType::Potion)
	{
		return;
	}

	UCHItemData* OldItem = Belt[Index];
	Belt[Index] = HandItem;
	HandItem = OldItem;
	OnInventoryChanged.Broadcast();
}

void UCHInventoryComponent::UsePotion(int32 Index)
{
	if (!Belt.IsValidIndex(Index) || !Belt[Index])
	{
		return;
	}

	// ChangeLife and ChangeMana never go over the max
	UCHStatsComponent* Stats = GetOwner()->FindComponentByClass<UCHStatsComponent>();
	Stats->ChangeLife(Belt[Index]->Life);
	Stats->ChangeMana(Belt[Index]->Mana);
	Belt[Index] = nullptr;
	OnInventoryChanged.Broadcast();
}

void UCHInventoryComponent::DropHandItem()
{
	HandItem = nullptr;
	OnInventoryChanged.Broadcast();
}

bool UCHInventoryComponent::CanPlace(const UCHItemData* Item, FIntPoint Cell) const
{
	if (Cell.X < 0 || Cell.Y < 0 || Cell.X + Item->Size.X > BagSize.X || Cell.Y + Item->Size.Y > BagSize.Y)
	{
		return false;
	}

	// two rectangles overlap when they overlap both from left to right and from top to bottom
	for (const FCHBagItem& Other : BagItems)
	{
		const bool bOverlapX = Cell.X < Other.Cell.X + Other.Data->Size.X && Other.Cell.X < Cell.X + Item->Size.X;
		const bool bOverlapY = Cell.Y < Other.Cell.Y + Other.Data->Size.Y && Other.Cell.Y < Cell.Y + Item->Size.Y;
		if (bOverlapX && bOverlapY)
		{
			return false;
		}
	}
	return true;
}

void UCHInventoryComponent::PutInBag(UCHItemData* Item, FIntPoint Cell)
{
	FCHBagItem NewItem;
	NewItem.Data = Item;
	NewItem.Cell = Cell;
	BagItems.Add(NewItem);
}
