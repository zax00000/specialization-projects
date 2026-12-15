#include "CHItemData.h"

namespace
{
	// the stat's name for the tooltip, with spaces between the words, e.g. ArmorClass becomes Armor Class
	FString GetStatName(ECHStat Stat)
	{
		return FName::NameToDisplayString(StaticEnum<ECHStat>()->GetNameStringByValue((int64)Stat), false);
	}
}

FString UCHItemData::GetTooltip() const
{
	FString Text = ItemName;
	for (const FCHModifier& Modifier : Modifiers)
	{
		switch (Modifier.Type)
		{
		case ECHModifierType::Flat:
			Text += FString::Printf(TEXT("\n+%g %s"), Modifier.Value, *GetStatName(Modifier.Stat));
			break;
		case ECHModifierType::PercentAdd:
			Text += FString::Printf(TEXT("\n+%g %% %s"), Modifier.Value, *GetStatName(Modifier.Stat));
			break;
		case ECHModifierType::PercentMult:
			Text += FString::Printf(TEXT("\n+%g %% %s (multiplied)"), Modifier.Value, *GetStatName(Modifier.Stat));
			break;
		}
	}
	if (Life > 0.f)
	{
		Text += FString::Printf(TEXT("\nRestores %g life"), Life);
	}
	if (Mana > 0.f)
	{
		Text += FString::Printf(TEXT("\nRestores %g mana"), Mana);
	}
	if (RequiredValue > 0.f)
	{
		Text += FString::Printf(TEXT("\nRequires %g %s"), RequiredValue, *GetStatName(RequiredStat));
	}
	return Text;
}
