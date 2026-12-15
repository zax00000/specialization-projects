#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "TBGHUD.generated.h"

class UUserWidget;

UCLASS()
class TURNBASEDGAME_API ATBGHUD : public AHUD
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	TSubclassOf<UUserWidget> WidgetClass;
};
