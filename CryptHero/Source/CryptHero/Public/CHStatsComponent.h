#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CHTypes.h"
#include "CHStatsComponent.generated.h"

class UCHClassData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCHStatChangedEvent, ECHStat, Stat);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FCHStatsEvent);

// the stats of a character: primary and derived stats with modifiers, life and mana, level and experience.
// Every change is announced with an event, the UI listens to them and never checks the values every frame.
UCLASS(ClassGroup = (CryptHero), meta = (BlueprintSpawnableComponent))
class CRYPTHERO_API UCHStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCHStatsComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	float GetStat(ECHStat Stat);
	void AddModifier(const FCHModifier& Modifier);
	void RemoveModifiers(const UObject* Source);
	void SpendStatPoint(ECHStat Stat);
	void AddExperience(int32 Amount);

	// current life and mana, they stay between 0 and the max
	void ChangeLife(float Amount);
	void ChangeMana(float Amount);

	float GetLife() const { return Life; }
	float GetMana() const { return Mana; }
	int32 GetLevel() const { return Level; }
	int32 GetExperience() const { return Experience; }
	int32 GetExperienceForNextLevel() const { return Level * ExperiencePerLevel; }
	int32 GetStatPoints() const { return StatPoints; }
	FString GetClassName() const;

	static bool IsPrimary(ECHStat Stat);

	UPROPERTY(BlueprintAssignable)
	FCHStatChangedEvent OnStatChanged;

	// current or max life or mana
	UPROPERTY(BlueprintAssignable)
	FCHStatsEvent OnVitalsChanged;

	// level, experience or stat points
	UPROPERTY(BlueprintAssignable)
	FCHStatsEvent OnLevelChanged;

protected:
	// runs when the character is spawned, before any BeginPlay, so the HUD can already read the stats
	virtual void InitializeComponent() override;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	TObjectPtr<UCHClassData> ClassData;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	int32 PointsPerLevel = 5;

	// for level 2, twice that for level 3 and so on
	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	int32 ExperiencePerLevel = 100;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float ManaPerSecond = 1.f;

private:
	float Calculate(ECHStat Stat);
	float GetBaseValue(ECHStat Stat);
	void MarkDirty(ECHStat Stat);
	void MarkDerivedDirty();
	void ClampVitals();

	UPROPERTY()
	TArray<FCHModifier> Modifiers;

	// the last value of each stat and whether it has to be calculated again, the index is the ECHStat
	TArray<float> CachedValues;
	TArray<bool> DirtyFlags;

	float Life = 0.f;
	float Mana = 0.f;
	int32 Level = 1;
	int32 Experience = 0;
	int32 StatPoints = 0;

	// mana comes back in whole points, so the UI isn't told about it every frame
	float ManaToAdd = 0.f;
};
