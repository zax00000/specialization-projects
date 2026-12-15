#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ISPlayerController.generated.h"

class AISRailway;
class AISTerrain;
class UUserWidget;

UENUM(BlueprintType)
enum class EISTool : uint8
{
	Corner,
	Tile,
	Station
};

// reads the keys and the mouse: moves the camera, chooses the tool, raises or lowers the ground under the mouse
// and builds or removes stations
UCLASS()
class ISLANDSHAPER_API AISPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AISPlayerController();

	virtual void PlayerTick(float DeltaTime) override;

	EISTool GetTool() const { return Tool; }
	int32 GetSeed() const;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	TSubclassOf<UUserWidget> HudClass;

	// shows the corner or tile under the mouse (BP_Brush, a ring decal with a radius of 50 cm that is scaled)
	UPROPERTY(EditDefaultsOnly, Category = "Brush")
	TSubclassOf<AActor> BrushClass;

private:
	void ReadSettingKeys();
	void MoveCamera(float DeltaTime);
	void UseTool();
	void ShowBrush(const FVector& Location, float Radius);

	UPROPERTY()
	TObjectPtr<AISTerrain> Terrain;

	UPROPERTY()
	TObjectPtr<AISRailway> Railway;

	UPROPERTY()
	TObjectPtr<AActor> Brush;

	EISTool Tool = EISTool::Tile;
};
