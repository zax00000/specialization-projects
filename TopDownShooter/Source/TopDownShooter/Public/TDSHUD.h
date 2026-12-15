#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "TDSHUD.generated.h"

class UUserWidget;

UCLASS()
class TOPDOWNSHOOTER_API ATDSHUD : public AHUD
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	TSubclassOf<UUserWidget> WidgetClass;
};
