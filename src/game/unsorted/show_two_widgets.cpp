/* armcc 5.04 b82 matched TU. */
/* FUN_005f3b8c (0x5F3B8C): shows or hides Unk63C258's place name. Written from the game's code. */
#include "grezzo/class_0063c258.h"
#include "grezzo/ui_layouts.h"

extern "C" {

s32 FUN_005f3b8c(Unk63C258* self, s32 visible) {
    UiWidgetPlace* place = &self->placeNameBase->place;

    if (visible) {
        UiWidget_SetVisible(place, true);
        UiWidget_SetVisible(&self->placeNameG->place, true);
    } else {
        UiWidget_SetVisible(place, false);
        UiWidget_SetVisible(&self->placeNameG->place, false);
    }
}
}
