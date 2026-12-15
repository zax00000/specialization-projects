#include "CHStatsComponent.h"
#include "CHClassData.h"

UCHStatsComponent::UCHStatsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	bWantsInitializeComponent = true;
}

void UCHStatsComponent::InitializeComponent()
{
	Super::InitializeComponent();

	CachedValues.Init(0.f, (int32)ECHStat::Count);
	DirtyFlags.Init(true, (int32)ECHStat::Count);

	Life = GetStat(ECHStat::MaxLife);
	Mana = GetStat(ECHStat::MaxMana);
}

void UCHStatsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// timed modifiers run out, backwards so removing one doesn't skip the next
	for (int32 Index = Modifiers.Num() - 1; Index >= 0; Index--)
	{
		if (Modifiers[Index].TimeLeft > 0.f)
		{
			Modifiers[Index].TimeLeft -= DeltaTime;
			if (Modifiers[Index].TimeLeft <= 0.f)
			{
				const ECHStat Stat = Modifiers[Index].Stat;
				Modifiers.RemoveAt(Index);
				MarkDirty(Stat);
			}
		}
	}

	if (Mana < GetStat(ECHStat::MaxMana))
	{
		ManaToAdd += ManaPerSecond * DeltaTime;
		if (ManaToAdd >= 1.f)
		{
			ChangeMana(1.f);
			ManaToAdd -= 1.f;
		}
	}
}

float UCHStatsComponent::GetStat(ECHStat Stat)
{
	// dirty flag: the value is only calculated again after something changed
	const int32 Index = (int32)Stat;
	if (DirtyFlags[Index])
	{
		CachedValues[Index] = Calculate(Stat);
		DirtyFlags[Index] = false;
	}
	return CachedValues[Index];
}

float UCHStatsComponent::Calculate(ECHStat Stat)
{
	float Flat = 0.f;
	float PercentAdd = 0.f;
	float PercentMult = 1.f;
	for (const FCHModifier& Modifier : Modifiers)
	{
		if (Modifier.Stat != Stat)
		{
			continue;
		}

		switch (Modifier.Type)
		{
		case ECHModifierType::Flat:
			Flat += Modifier.Value;
			break;
		case ECHModifierType::PercentAdd:
			PercentAdd += Modifier.Value / 100.f;
			break;
		case ECHModifierType::PercentMult:
			PercentMult *= 1.f + Modifier.Value / 100.f;
			break;
		}
	}
	return (GetBaseValue(Stat) + Flat) * (1.f + PercentAdd) * PercentMult;
}

float UCHStatsComponent::GetBaseValue(ECHStat Stat)
{
	// the start values and the formulas are in the class data
	switch (Stat)
	{
	case ECHStat::Strength:
		return ClassData->Strength;
	case ECHStat::Dexterity:
		return ClassData->Dexterity;
	case ECHStat::Vitality:
		return ClassData->Vitality;
	case ECHStat::Magic:
		return ClassData->Magic;
	case ECHStat::MaxLife:
		return ClassData->BaseLife + GetStat(ECHStat::Vitality) * ClassData->LifePerVitality + Level * ClassData->LifePerLevel;
	case ECHStat::MaxMana:
		return ClassData->BaseMana + GetStat(ECHStat::Magic) * ClassData->ManaPerMagic + Level * ClassData->ManaPerLevel;
	case ECHStat::Damage:
		return ClassData->BaseDamage + GetStat(ECHStat::Strength) * ClassData->DamagePerStrength;
	case ECHStat::ArmorClass:
		return GetStat(ECHStat::Dexterity) * ClassData->ArmorPerDexterity;
	case ECHStat::ToHit:
		return ClassData->BaseToHit + GetStat(ECHStat::Dexterity) * ClassData->ToHitPerDexterity + Level * ClassData->ToHitPerLevel;
	default:
		return 0.f;
	}
}

void UCHStatsComponent::MarkDirty(ECHStat Stat)
{
	DirtyFlags[(int32)Stat] = true;
	OnStatChanged.Broadcast(Stat);

	if (IsPrimary(Stat))
	{
		MarkDerivedDirty();
	}
	if (Stat == ECHStat::MaxLife || Stat == ECHStat::MaxMana)
	{
		ClampVitals();
	}
}

void UCHStatsComponent::MarkDerivedDirty()
{
	MarkDirty(ECHStat::MaxLife);
	MarkDirty(ECHStat::MaxMana);
	MarkDirty(ECHStat::Damage);
	MarkDirty(ECHStat::ArmorClass);
	MarkDirty(ECHStat::ToHit);
}

void UCHStatsComponent::ClampVitals()
{
	Life = FMath::Min(Life, GetStat(ECHStat::MaxLife));
	Mana = FMath::Min(Mana, GetStat(ECHStat::MaxMana));
	OnVitalsChanged.Broadcast();
}

void UCHStatsComponent::AddModifier(const FCHModifier& Modifier)
{
	Modifiers.Add(Modifier);
	MarkDirty(Modifier.Stat);
}

void UCHStatsComponent::RemoveModifiers(const UObject* Source)
{
	// takes away exactly what this source added, nothing else
	for (int32 Index = Modifiers.Num() - 1; Index >= 0; Index--)
	{
		if (Modifiers[Index].Source == Source)
		{
			const ECHStat Stat = Modifiers[Index].Stat;
			Modifiers.RemoveAt(Index);
			MarkDirty(Stat);
		}
	}
}

void UCHStatsComponent::SpendStatPoint(ECHStat Stat)
{
	if (StatPoints <= 0 || !IsPrimary(Stat))
	{
		return;
	}

	// a stat point is a +1 modifier that stays for good, this component is its source
	StatPoints--;
	FCHModifier Point;
	Point.Stat = Stat;
	Point.Value = 1.f;
	Point.Source = this;
	AddModifier(Point);
	OnLevelChanged.Broadcast();
}

void UCHStatsComponent::AddExperience(int32 Amount)
{
	Experience += Amount;
	while (Experience >= GetExperienceForNextLevel())
	{
		Experience -= GetExperienceForNextLevel();
		Level++;
		StatPoints += PointsPerLevel;

		// the level is in the formulas, and a new level fills life and mana
		MarkDerivedDirty();
		Life = GetStat(ECHStat::MaxLife);
		Mana = GetStat(ECHStat::MaxMana);
		OnVitalsChanged.Broadcast();
	}
	OnLevelChanged.Broadcast();
}

void UCHStatsComponent::ChangeLife(float Amount)
{
	Life = FMath::Clamp(Life + Amount, 0.f, GetStat(ECHStat::MaxLife));
	OnVitalsChanged.Broadcast();
}

void UCHStatsComponent::ChangeMana(float Amount)
{
	Mana = FMath::Clamp(Mana + Amount, 0.f, GetStat(ECHStat::MaxMana));
	OnVitalsChanged.Broadcast();
}

FString UCHStatsComponent::GetClassName() const
{
	return ClassData->ClassName;
}

bool UCHStatsComponent::IsPrimary(ECHStat Stat)
{
	return Stat == ECHStat::Strength || Stat == ECHStat::Dexterity || Stat == ECHStat::Vitality || Stat == ECHStat::Magic;
}
