#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CHItemSlot.generated.h"

class UButton;
class UCHInventoryComponent;
class UCHItemData;
class UTextBlock;

UENUM(BlueprintType)
enum class ECHSlotKind : uint8
{
	Bag,
	Equipment,
	Belt
};

// parent of WBP_ItemSlot: a button that shows one item (or nothing) and tells the inventory when it is clicked.
// The equipment and belt slots are placed in WBP_HUD and update themselves, the HUD makes the bag cells and items.
UCLASS(Abstract)
class CRYPTHERO_API UCHItemSlot : public UUserWidget
{
	GENERATED_BODY()

public:
	void ShowItem(UCHItemData* Item);

	UPROPERTY(EditAnywhere, Category = "Slot")
	ECHSlotKind Kind = ECHSlotKind::Bag;

	// equipment: 0 weapon, 1 armor, 2 ring. Belt: the belt slot.
	UPROPERTY(EditAnywhere, Category = "Slot")
	int32 Index = 0;

	// bag only, set by the HUD
	FIntPoint Cell = FIntPoint(0, 0);

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(EditAnywhere, Category = "Slot")
	FLinearColor EmptyColor = FLinearColor(0.07f, 0.07f, 0.09f);

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SlotButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NameText;

private:
	UFUNCTION()
	void ShowSlotItem();

	UFUNCTION()
	void HandleClicked();

	UPROPERTY()
	TObjectPtr<UCHInventoryComponent> Inventory;
};
