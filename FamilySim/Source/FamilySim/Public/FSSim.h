#pragma once

#include "CoreMinimal.h"
#include "FSSmartObject.h"
#include "FSSim.generated.h"

UENUM()
enum class EFSActionType : uint8
{
	Walk,
	Use,
	Wait
};

// one entry of a sim's action queue
USTRUCT()
struct FFSAction
{
	GENERATED_BODY()

	EFSActionType Type = EFSActionType::Wait;

	UPROPERTY()
	TObjectPtr<AFSSmartObject> Target;

	// what the sim does with the target
	FFSInteraction Interaction;

	// game minutes since the action started
	float Minutes = 0.f;
};

// a family member: needs go down over time, utility AI picks what to do, the action queue does it.
// It's a smart object too, the other sims use it to talk.
UCLASS(Abstract)
class FAMILYSIM_API AFSSim : public AFSSmartObject
{
	GENERATED_BODY()

public:
	AFSSim();

	virtual void Tick(float DeltaSeconds) override;
	virtual bool IsFree() const override;
	virtual void Reserve(AFSSim* NewUser) override;
	virtual void Use(AFSSim* Sim, const FFSInteraction& Interaction, float Minutes) override;

	float GetNeed(EFSNeed WhichNeed) const;
	void AddNeed(EFSNeed WhichNeed, float Amount);
	FString GetActionText() const;

protected:
	virtual void UpdateLabel() override;

	// 0 to 100, set on each sim in the level
	UPROPERTY(EditAnywhere, Category = "Needs")
	float Hunger = 60.f;

	UPROPERTY(EditAnywhere, Category = "Needs")
	float Energy = 70.f;

	UPROPERTY(EditAnywhere, Category = "Needs")
	float Fun = 50.f;

	UPROPERTY(EditAnywhere, Category = "Needs")
	float Social = 50.f;

	// how much each need goes down per game minute
	UPROPERTY(EditAnywhere, Category = "Needs")
	float HungerDecay = 0.08f;

	UPROPERTY(EditAnywhere, Category = "Needs")
	float EnergyDecay = 0.04f;

	UPROPERTY(EditAnywhere, Category = "Needs")
	float FunDecay = 0.1f;

	UPROPERTY(EditAnywhere, Category = "Needs")
	float SocialDecay = 0.06f;

	// an interaction needs a higher score than this to be worth doing
	UPROPERTY(EditDefaultsOnly, Category = "Utility")
	float MinAcceptableScore = 5.f;

	// the score is divided by 1 + meters * this, so far away objects score less
	UPROPERTY(EditDefaultsOnly, Category = "Utility")
	float DistanceFalloff = 0.1f;

	// game minutes to wait when nothing is worth using or everything is in use
	UPROPERTY(EditDefaultsOnly, Category = "Utility")
	float WaitMinutes = 20.f;

	// cm per second
	UPROPERTY(EditDefaultsOnly, Category = "Utility")
	float WalkSpeed = 300.f;

private:
	void ChooseNextActions();
	float GetScore(const FFSInteraction& Interaction) const;
	float Urgency(EFSNeed WhichNeed) const;
	bool RunAction(FFSAction& Action, float Minutes, float DeltaSeconds);

	UPROPERTY()
	TArray<FFSAction> Queue;
};
