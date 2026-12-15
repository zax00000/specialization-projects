#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PBTypes.h"
#include "PBPeg.generated.h"

class UMaterialInterface;
class UStaticMeshComponent;

UCLASS(Abstract)
class PEBBLE_API APBPeg : public AActor
{
	GENERATED_BODY()

public:
	APBPeg();

	UPROPERTY(EditAnywhere, Category = "Peg")
	EPBPegType PegType = EPBPegType::Blue;

	void SetPegType(EPBPegType NewType);
	EPBPegType GetPegType() const { return PegType; }
	bool IsLit() const { return bLit; }

	void Light();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TObjectPtr<UMaterialInterface> BlueMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TObjectPtr<UMaterialInterface> OrangeMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TObjectPtr<UMaterialInterface> BlueLitMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TObjectPtr<UMaterialInterface> OrangeLitMaterial;

	UPROPERTY(VisibleAnywhere, Category = "Pebble")
	TObjectPtr<UStaticMeshComponent> Mesh;

private:
	void UpdateMaterial();

	bool bLit = false;
};