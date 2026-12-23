/* armcc 5.04 b82 matched TU. */
/* ScheduleScreen_DrawEntry (0x5ABA34): draws its layouts. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

extern "C" {

void ScheduleScreen_DrawEntry(ScheduleScreen* self) {
    u32 i;

    LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->entryPage, 5, 0);
    for (i = 0; i < 6; i++) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->entryRows[i], 5, 1);
    }
    for (i = 0; i < 6; i++) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->entryIcons[i], 5, 2);
    }
    if (self->entryCursor != NULL && self->cursorsActive == 1) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->entryCursor, 5, 3);
    }
}
}
