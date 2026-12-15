#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CHClassData.generated.h"

// a character class: the stats it starts with and the numbers of its formulas (Content/Data, DA_Warrior, DA_Sorcerer)
UCLASS(BlueprintType)
class CRYPTHERO_API UCHClassData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Class")
	FString ClassName;

	// the primary stats at level 1
	UPROPERTY(EditAnywhere, Category = "Start")
	float Strength = 20.f;

	UPROPERTY(EditAnywhere, Category = "Start")
	float Dexterity = 20.f;

	UPROPERTY(EditAnywhere, Category = "Start")
	float Vitality = 20.f;

	UPROPERTY(EditAnywhere, Category = "Start")
	float Magic = 20.f;

	// MaxLife = BaseLife + Vitality * LifePerVitality + Level * LifePerLevel
	UPROPERTY(EditAnywhere, Category = "Formulas")
	float BaseLife = 18.f;

	UPROPERTY(EditAnywhere, Category = "Formulas")
	float LifePerVitality = 2.f;

	UPROPERTY(EditAnywhere, Category = "Formulas")
	float LifePerLevel = 2.f;

	// MaxMana = BaseMana + Magic * ManaPerMagic + Level * ManaPerLevel
	UPROPERTY(EditAnywhere, Category = "Formulas")
	float BaseMana = 0.f;

	UPROPERTY(EditAnywhere, Category = "Formulas")
	float ManaPerMagic = 1.f;

	UPROPERTY(EditAnywhere, Category = "Formulas")
	float ManaPerLevel = 1.f;

	// Damage = BaseDamage + Strength * DamagePerStrength
	UPROPERTY(EditAnywhere, Category = "Formulas")
	float BaseDamage = 1.f;

	UPROPERTY(EditAnywhere, Category = "Formulas")
	float DamagePerStrength = 0.2f;

	// ArmorClass = Dexterity * ArmorPerDexterity
	UPROPERTY(EditAnywhere, Category = "Formulas")
	float ArmorPerDexterity = 0.2f;

	// ToHit = BaseToHit + Dexterity * ToHitPerDexterity + Level * ToHitPerLevel, in percent
	UPROPERTY(EditAnywhere, Category = "Formulas")
	float BaseToHit = 50.f;

	UPROPERTY(EditAnywhere, Category = "Formulas")
	float ToHitPerDexterity = 0.5f;

	UPROPERTY(EditAnywhere, Category = "Formulas")
	float ToHitPerLevel = 1.f;
};
