#include "PBHUD.h"

#include "Blueprint/UserWidget.h"

void APBHUD::BeginPlay()
{
	Super::BeginPlay();

	if (WidgetClass)
	{
		UUserWidget* Widget = CreateWidget<UUserWidget>(GetOwningPlayerController(), WidgetClass);
		Widget->AddToViewport();
	}
}