#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TBGTypes.h"
#include "TBGUnit.generated.h"

class ATBGTile;
class UMaterialInterface;
class UStaticMeshComponent;
class UTextRenderComponent;

// meshes and numbers are in BP_Soldier, BP_Sniper and BP_Brawler
UCLASS(Abstract)
class TURNBASEDGAME_API ATBGUnit : public AActor
{
	GENERATED_BODY()

public:
	ATBGUnit();

	virtual void Tick(float DeltaSeconds) override;
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	void PlaceOnTile(ATBGTile* NewTile);
	void MoveToTile(ATBGTile* NewTile);
	void Attack(ATBGUnit* Target);
	void ResetActions();
	void UseAllActions();

	bool CanMove() const { return !bMoved; }
	bool CanAttack() const { return !bAttacked; }

	ETBGTeam GetTeam() const { return Team; }
	ATBGTile* GetTile() const { return Tile; }
	FString GetUnitName() const { return UnitName; }
	float GetHealth() const { return Health; }
	float GetMaxHealth() const { return MaxHealth; }
	int32 GetMoveRange() const { return MoveRange; }
	int32 GetAttackRange() const { return AttackRange; }
	float GetAttackDamage() const { return AttackDamage; }

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	// set on each unit placed in the level
	UPROPERTY(EditAnywhere, Category = "Unit")
	ETBGTeam Team = ETBGTeam::Blue;

	UPROPERTY(EditDefaultsOnly, Category = "Unit")
	FString UnitName;

	UPROPERTY(EditDefaultsOnly, Category = "Unit")
	float MaxHealth = 100.f;

	// in tiles
	UPROPERTY(EditDefaultsOnly, Category = "Unit")
	int32 MoveRange = 4;

	// in tiles
	UPROPERTY(EditDefaultsOnly, Category = "Unit")
	int32 AttackRange = 4;

	UPROPERTY(EditDefaultsOnly, Category = "Unit")
	float AttackDamage = 30.f;

	// cm per second, only how fast it slides to the new tile
	UPROPERTY(EditDefaultsOnly, Category = "Unit")
	float MoveSpeed = 1200.f;

	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TObjectPtr<UMaterialInterface> BlueMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TObjectPtr<UMaterialInterface> RedMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TObjectPtr<UMaterialInterface> UsedMaterial;

private:
	void UpdateLook();

	UPROPERTY(VisibleAnywhere, Category = "Unit")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category = "Unit")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, Category = "Unit")
	TObjectPtr<UTextRenderComponent> HealthText;

	UPROPERTY()
	TObjectPtr<ATBGTile> Tile;

	float Health = 0.f;
	bool bMoved = false;
	bool bAttacked = false;
};
