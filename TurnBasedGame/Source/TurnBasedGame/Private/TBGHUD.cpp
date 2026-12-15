#include "TBGHUD.h"

#include "Blueprint/UserWidget.h"

void ATBGHUD::BeginPlay()
{
	Super::BeginPlay();

	if (WidgetClass)
	{
		UUserWidget* Widget = CreateWidget<UUserWidget>(GetOwningPlayerController(), WidgetClass);
		Widget->AddToViewport();
	}
}
