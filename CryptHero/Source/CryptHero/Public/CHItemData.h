#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CHTypes.h"
#include "CHItemData.generated.h"

UENUM(BlueprintType)
enum class ECHItemType : uint8
{
	// the first three are also the three equipment slots
	Weapon,
	Armor,
	Ring,
	Potion
};

// an item, the same for every copy of it (Content/Data/Items)
UCLASS(BlueprintType)
class CRYPTHERO_API UCHItemData : public UDataAsset
{
	GENERATED_BODY()

public:
	// the name, the modifiers, what it restores and what it needs
	FString GetTooltip() const;

	UPROPERTY(EditAnywhere, Category = "Item")
	FString ItemName;

	UPROPERTY(EditAnywhere, Category = "Item")
	ECHItemType Type = ECHItemType::Weapon;

	// cells in the bag, X wide and Y high
	UPROPERTY(EditAnywhere, Category = "Item")
	FIntPoint Size = FIntPoint(1, 1);

	// the item has no icon, its slot gets this color
	UPROPERTY(EditAnywhere, Category = "Item")
	FLinearColor Color = FLinearColor::Gray;

	// the hero needs at least this much of the stat to equip it, 0 = no requirement
	UPROPERTY(EditAnywhere, Category = "Equipment")
	ECHStat RequiredStat = ECHStat::Strength;

	UPROPERTY(EditAnywhere, Category = "Equipment")
	float RequiredValue = 0.f;

	// added to the hero's stats while the item is equipped
	UPROPERTY(EditAnywhere, Category = "Equipment")
	TArray<FCHModifier> Modifiers;

	UPROPERTY(EditAnywhere, Category = "Potion")
	float Life = 0.f;

	UPROPERTY(EditAnywhere, Category = "Potion")
	float Mana = 0.f;
};
