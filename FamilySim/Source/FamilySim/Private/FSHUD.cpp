#include "FSHUD.h"

#include "Blueprint/UserWidget.h"

void AFSHUD::BeginPlay()
{
	Super::BeginPlay();

	if (WidgetClass)
	{
		UUserWidget* Widget = CreateWidget<UUserWidget>(GetOwningPlayerController(), WidgetClass);
		Widget->AddToViewport();
	}
}
