#include "FSSmartObject.h"
#include "FSSim.h"

#include "Components/TextRenderComponent.h"

AFSSmartObject::AFSSmartObject()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Label = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Label"));
	Label->SetupAttachment(Root);
}

void AFSSmartObject::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	UpdateLabel();
}

bool AFSSmartObject::IsFree() const
{
	return User == nullptr;
}

void AFSSmartObject::Reserve(AFSSim* NewUser)
{
	User = NewUser;
	UpdateLabel();
}

void AFSSmartObject::Release()
{
	User = nullptr;
	UpdateLabel();
}

void AFSSmartObject::Use(AFSSim* Sim, const FFSInteraction& Interaction, float Minutes)
{
	for (const FFSAdvertisement& Ad : Interaction.Ads)
	{
		Sim->AddNeed(Ad.Need, Ad.Gain / Interaction.Duration * Minutes);
	}
}

void AFSSmartObject::UpdateLabel()
{
	// the name, and under it who is using it right now
	FString Text = ObjectName;
	if (User)
	{
		Text += TEXT("\n") + User->GetObjectName();
	}
	Label->SetText(FText::FromString(Text));
}
