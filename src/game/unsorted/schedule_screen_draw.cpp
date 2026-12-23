/* armcc 5.04 b82 matched TU. */
/* ScheduleScreen_DrawList (0x5AA368): queues the list, and its cursor while the list has items and the cursors show.
 * ScheduleScreen_DrawTouchA (0x5AB9D4): queues the touch screen's layout, and its overlay while it shows. Written
 * from the game's code. */
#include "global.h"
#include "z3Dschedule.h"
#include "grezzo/class_0063a0dc.h"

extern "C" {

void ScheduleScreen_DrawList(ScheduleScreen* self) {
    if (self->list != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->list, 2, 0);
    }
    if (self->listCursor != NULL && self->listCount != 0 && self->cursorsActive == 1) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->listCursor, 2, 1);
    }
}

void ScheduleScreen_DrawTouchA(ScheduleScreen* self) {
    if (self->touchA != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->touchA, 5, 0);
        if (self->topOverlayShown && self->touchOverlayShown && self->unk_59C != 0) {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->touchOverlay, 5, 0);
        }
    }
}
}
