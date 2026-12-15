#include "TDSHUD.h"

#include "Blueprint/UserWidget.h"

void ATDSHUD::BeginPlay()
{
	Super::BeginPlay();

	if (WidgetClass)
	{
		UUserWidget* Widget = CreateWidget<UUserWidget>(GetOwningPlayerController(), WidgetClass);
		Widget->AddToViewport();
	}
}
