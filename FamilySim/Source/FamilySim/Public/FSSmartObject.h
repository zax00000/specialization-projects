#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FSTypes.h"
#include "FSSmartObject.generated.h"

class AFSSim;
class UTextRenderComponent;

// anything a sim can use: it advertises its interactions and Use does them (smart object pattern)
UCLASS(Abstract)
class FAMILYSIM_API AFSSmartObject : public AActor
{
	GENERATED_BODY()

public:
	AFSSmartObject();

	virtual bool IsFree() const;
	virtual void Reserve(AFSSim* NewUser);
	void Release();
	virtual void Use(AFSSim* Sim, const FFSInteraction& Interaction, float Minutes);

	FString GetObjectName() const { return ObjectName; }
	const TArray<FFSInteraction>& GetInteractions() const { return Interactions; }
	float GetUseDistance() const { return UseDistance; }
	AFSSim* GetUser() const { return User; }

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void UpdateLabel();

	// set in the Blueprint, and on each sim in the level
	UPROPERTY(EditAnywhere, Category = "Smart Object")
	FString ObjectName;

	UPROPERTY(EditDefaultsOnly, Category = "Smart Object")
	TArray<FFSInteraction> Interactions;

	// how far from it a sim stands while using it, in cm
	UPROPERTY(EditDefaultsOnly, Category = "Smart Object")
	float UseDistance = 120.f;

	UPROPERTY(VisibleAnywhere, Category = "Smart Object")
	TObjectPtr<UTextRenderComponent> Label;

private:
	UPROPERTY(VisibleAnywhere, Category = "Smart Object")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY()
	TObjectPtr<AFSSim> User;
};
