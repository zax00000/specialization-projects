#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CHItemData.h"
#include "CHInventoryComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FCHInventoryEvent);

// an item lying in the bag, Cell is its top left corner
USTRUCT()
struct FCHBagItem
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UCHItemData> Data;

	FIntPoint Cell = FIntPoint(0, 0);
};

// the bag, the equipment slots and the belt of the hero.
// An item is moved like in Diablo: a click takes it into the hand, a click on a free place puts it down.
UCLASS(ClassGroup = (CryptHero), meta = (BlueprintSpawnableComponent))
class CRYPTHERO_API UCHInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCHInventoryComponent();

	// a potion goes to a free belt slot, everything else to the first free place in the bag. False when there is no room.
	bool AddItem(UCHItemData* Item);

	// what happens when one of the slots in the HUD is clicked
	void ClickBag(FIntPoint Cell);
	void ClickEquipment(ECHItemType Slot);
	void ClickBelt(int32 Index);

	// drinks the potion in this belt slot
	void UsePotion(int32 Index);

	// throws the item in the hand away, so it can't get stuck there when it fits nowhere
	void DropHandItem();

	const TArray<FCHBagItem>& GetBagItems() const { return BagItems; }
	UCHItemData* GetEquipped(ECHItemType Slot) const { return Equipped[(int32)Slot]; }
	UCHItemData* GetBeltItem(int32 Index) const { return Belt[Index]; }
	UCHItemData* GetHandItem() const { return HandItem; }
	FIntPoint GetBagSize() const { return BagSize; }

	UPROPERTY(BlueprintAssignable)
	FCHInventoryEvent OnInventoryChanged;

protected:
	// runs before any BeginPlay, so the HUD can already read the items
	virtual void InitializeComponent() override;

	// cells, X wide and Y high
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FIntPoint BagSize = FIntPoint(8, 4);

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	int32 BeltSlots = 4;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TArray<TObjectPtr<UCHItemData>> StartItems;

private:
	bool CanPlace(const UCHItemData* Item, FIntPoint Cell) const;
	void PutInBag(UCHItemData* Item, FIntPoint Cell);

	UPROPERTY()
	TArray<FCHBagItem> BagItems;

	// one per equipment slot (weapon, armor, ring), empty slots are nullptr
	UPROPERTY()
	TArray<TObjectPtr<UCHItemData>> Equipped;

	UPROPERTY()
	TArray<TObjectPtr<UCHItemData>> Belt;

	// the item that was clicked and waits for a new place
	UPROPERTY()
	TObjectPtr<UCHItemData> HandItem;
};
