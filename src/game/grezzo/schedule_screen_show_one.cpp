/* armcc 5.04 b82 matched TU. */
/* FUN_005ae8e0 (0x5AE8E0): shows one of the notebook's three widgets at +0x620, by touchOverlayShown's value, and
 * hides the others. Written from the game's code. */
#include "global.h"

extern "C" void FUN_005ae8e0(ScheduleScreen* self) {
    for (s32 i = 0; i < 3; i++) {
        UiWidgetPlace* place = &self->unk_620[i]->place;

        if (((s8)self->touchOverlayShown + 1) / 2 - 1 == i) {
            UiWidgetPlace_SetVisible(place, true);
        } else {
            UiWidgetPlace_SetVisible(place, false);
        }
    }
}
