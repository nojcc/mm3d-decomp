/* armcc 5.04 b82 matched TU. */
/* UiWidget_SetVisible (0x1E11AC): shows or hides a widget, and marks the change. The layouts' code mostly inlines it
 * (UiWidgetPlace_SetVisible, include/z3Dlayout.h). Written from the game's code; no assert string names the file. */
#include "grezzo/ui_layouts.h"

extern "C" {

void UiWidget_SetVisible(UiWidgetPlace* place, bool visible) {
    UiWidgetPlace_SetVisible(place, visible);
}
}
