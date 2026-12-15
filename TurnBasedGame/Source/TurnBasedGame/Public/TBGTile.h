#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TBGTile.generated.h"

class UMaterialInterface;
class UStaticMeshComponent;

UENUM()
enum class ETBGTileState : uint8
{
	Normal,
	Selected,
	Move,
	Attack
};

// one square of the board, the board is made of tiles placed in the level
UCLASS(Abstract)
class TURNBASEDGAME_API ATBGTile : public AActor
{
	GENERATED_BODY()

public:
	ATBGTile();

	void SetState(ETBGTileState NewState);
	ETBGTileState GetState() const { return State; }

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TObjectPtr<UMaterialInterface> NormalMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TObjectPtr<UMaterialInterface> SelectedMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TObjectPtr<UMaterialInterface> MoveMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TObjectPtr<UMaterialInterface> AttackMaterial;

private:
	UPROPERTY(VisibleAnywhere, Category = "Tile")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category = "Tile")
	TObjectPtr<UStaticMeshComponent> Mesh;

	ETBGTileState State = ETBGTileState::Normal;
};
