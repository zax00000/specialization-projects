#include "FSSim.h"
#include "FSGameMode.h"

#include "Components/TextRenderComponent.h"
#include "Engine/World.h"

AFSSim::AFSSim()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AFSSim::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const AFSGameMode* GameMode = GetWorld()->GetAuthGameMode<AFSGameMode>();
	const float Minutes = DeltaSeconds * GameMode->GetMinutesPerSecond();

	AddNeed(EFSNeed::Hunger, -HungerDecay * Minutes);
	AddNeed(EFSNeed::Energy, -EnergyDecay * Minutes);
	AddNeed(EFSNeed::Fun, -FunDecay * Minutes);
	AddNeed(EFSNeed::Social, -SocialDecay * Minutes);

	// someone is talking to this sim, it waits until they are done
	if (GetUser())
	{
		return;
	}

	// something new is chosen only when the whole queue is done
	if (Queue.Num() == 0)
	{
		ChooseNextActions();
	}

	const bool bFinished = RunAction(Queue[0], Minutes, DeltaSeconds);
	if (bFinished)
	{
		Queue.RemoveAt(0);
	}
}

bool AFSSim::IsFree() const
{
	// only a sim that is just waiting can be talked to
	const bool bWaiting = Queue.Num() == 1 && Queue[0].Type == EFSActionType::Wait;
	return Super::IsFree() && bWaiting;
}

void AFSSim::Reserve(AFSSim* NewUser)
{
	Super::Reserve(NewUser);

	// it stops waiting and stands still while it's being talked to
	Queue.Empty();
}

void AFSSim::Use(AFSSim* Sim, const FFSInteraction& Interaction, float Minutes)
{
	// talking is good for both of them
	Super::Use(Sim, Interaction, Minutes);
	Super::Use(this, Interaction, Minutes);
}

float AFSSim::GetNeed(EFSNeed WhichNeed) const
{
	switch (WhichNeed)
	{
	case EFSNeed::Hunger:
		return Hunger;
	case EFSNeed::Energy:
		return Energy;
	case EFSNeed::Fun:
		return Fun;
	default:
		return Social;
	}
}

void AFSSim::AddNeed(EFSNeed WhichNeed, float Amount)
{
	switch (WhichNeed)
	{
	case EFSNeed::Hunger:
		Hunger = FMath::Clamp(Hunger + Amount, 0.f, 100.f);
		break;
	case EFSNeed::Energy:
		Energy = FMath::Clamp(Energy + Amount, 0.f, 100.f);
		break;
	case EFSNeed::Fun:
		Fun = FMath::Clamp(Fun + Amount, 0.f, 100.f);
		break;
	default:
		Social = FMath::Clamp(Social + Amount, 0.f, 100.f);
		break;
	}
}

FString AFSSim::GetActionText() const
{
	if (GetUser())
	{
		return TEXT("Talk to ") + GetUser()->GetObjectName();
	}

	// the whole queue, the first one is happening now
	TArray<FString> Steps;
	for (const FFSAction& Action : Queue)
	{
		if (Action.Type == EFSActionType::Wait)
		{
			Steps.Add(TEXT("Wait"));
		}
		else if (Action.Type == EFSActionType::Walk)
		{
			Steps.Add(TEXT("Go to ") + Action.Target->GetObjectName());
		}
		else
		{
			Steps.Add(Action.Interaction.DisplayName);
		}
	}
	return FString::Join(Steps, TEXT("  >  "));
}

void AFSSim::UpdateLabel()
{
	Label->SetText(FText::FromString(ObjectName));
}

void AFSSim::ChooseNextActions()
{
	// utility AI from the lectures: every interaction of every free smart object gets a score from
	// what it advertises, and far away objects score less
	FFSAction Action;
	float BestScore = MinAcceptableScore;

	const AFSGameMode* GameMode = GetWorld()->GetAuthGameMode<AFSGameMode>();
	for (AFSSmartObject* Object : GameMode->GetSmartObjects())
	{
		if (Object == this || !Object->IsFree())
		{
			continue;
		}

		const float Meters = GetDistanceTo(Object) / 100.f;
		for (const FFSInteraction& Interaction : Object->GetInteractions())
		{
			const float Score = GetScore(Interaction) / (1.f + Meters * DistanceFalloff);
			if (Score > BestScore)
			{
				BestScore = Score;
				Action.Target = Object;
				Action.Interaction = Interaction;
			}
		}
	}

	if (!Action.Target)
	{
		Action.Type = EFSActionType::Wait;
		Queue.Add(Action);
		return;
	}

	// reserved right away, so nobody takes it while this sim walks there
	Action.Target->Reserve(this);
	Action.Type = EFSActionType::Walk;
	Queue.Add(Action);
	Action.Type = EFSActionType::Use;
	Queue.Add(Action);
}

float AFSSim::GetScore(const FFSInteraction& Interaction) const
{
	float Score = 0.f;
	for (const FFSAdvertisement& Ad : Interaction.Ads)
	{
		// a need can't go over 100, so only the part of the gain that still fits counts
		float Gain = Ad.Gain;
		if (Gain > 0.f)
		{
			Gain = FMath::Min(Gain, 100.f - GetNeed(Ad.Need));
		}
		Score += Urgency(Ad.Need) * Gain;
	}
	return Score;
}

float AFSSim::Urgency(EFSNeed WhichNeed) const
{
	const float Lack = FMath::Clamp(1.f - GetNeed(WhichNeed) / 100.f, 0.f, 1.f);

	// hunger and energy get urgent late but fast (quadratic), fun and social right away (linear)
	if (WhichNeed == EFSNeed::Hunger || WhichNeed == EFSNeed::Energy)
	{
		return Lack * Lack;
	}
	return Lack;
}

bool AFSSim::RunAction(FFSAction& Action, float Minutes, float DeltaSeconds)
{
	Action.Minutes += Minutes;

	if (Action.Type == EFSActionType::Wait)
	{
		return Action.Minutes >= WaitMinutes;
	}

	if (Action.Type == EFSActionType::Walk)
	{
		// straight to the object, stopping UseDistance away from it
		FVector ToTarget = Action.Target->GetActorLocation() - GetActorLocation();
		ToTarget.Z = 0.f;
		const float Distance = ToTarget.Size();
		const float Step = WalkSpeed * DeltaSeconds;

		// less than one step left counts as there, an exact stop can miss by a tiny bit forever
		if (Distance - Action.Target->GetUseDistance() <= Step)
		{
			return true;
		}

		SetActorLocation(GetActorLocation() + ToTarget.GetSafeNormal() * Step);
		return false;
	}

	// the smart object decides what using it does
	Action.Target->Use(this, Action.Interaction, Minutes);

	if (Action.Minutes >= Action.Interaction.Duration)
	{
		Action.Target->Release();
		return true;
	}
	return false;
}
