


#include "UI/Widgets/AuraMyUserWidget.h"

void UAuraMyUserWidget::SetWidgetController(UObject* InWidgetController)
{
	WidgetController = InWidgetController;
	WidgetControllerSet();
}
