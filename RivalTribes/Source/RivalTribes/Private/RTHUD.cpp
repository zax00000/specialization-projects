#include "RTHUD.h"

#include "Blueprint/UserWidget.h"

void ARTHUD::BeginPlay()
{
	Super::BeginPlay();

	if (WidgetClass)
	{
		UUserWidget* Widget = CreateWidget<UUserWidget>(GetOwningPlayerController(), WidgetClass);
		Widget->AddToViewport();
	}
}
