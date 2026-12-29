/* armcc 5.04 b82 matched TU. */
/* ScheduleScreen_ListMove (0x5B120C), of the Bombers' Notebook's ScheduleScreen (include/z3Dschedule.h): moves the
 * list's cursor by one item or four and scrolls the list. Written from the game's code; no zeldaret counterpart, and no
 * assert string names the file. */
#include "z3Dschedule.h"
#include "z3Dlayout.h"

extern "C" {

bool ScheduleScreen_ListMove(ScheduleScreen* self, UiScreenContext* context) {
    const char* animName = NULL;
    s32 parts = 0;

    if (self->unk_248->playing) {
        ScheduleScreen_ListShow(self, context, 0x18, NULL);
    }

    switch (self->listMove) {
        case 1:
            if (self->listIndex > 1) {
                self->listIndex--;
                if (self->listIndex != 0 && self->listTop > self->listIndex - 3) {
                    self->listTop = self->listIndex - 3;
                    animName = "plate_up_anim";
                    parts = 1;
                    self->unk_258 = 1;
                } else {
                    self->unk_258 = 2;
                }
                parts |= 0x26;
            }
            break;
        case 2:
            if (self->listIndex < self->listCount - 1) {
                self->listIndex++;
                if (self->listIndex != self->listCount - 1 && self->listTop + 5 < self->listIndex) {
                    self->listTop = self->listIndex - 5;
                    animName = "plate_down_anim";
                    parts = 1;
                    self->unk_258 = 1;
                } else {
                    self->unk_258 = 2;
                }
                parts |= 0x26;
            }
            break;
        case 3:
            if (ScheduleScreen_ListJump(self, self->listIndex - 4)) {
                parts = SCHEDULE_LIST_SHOW_ALL;
                self->listMove = 1;
            }
            break;
        case 4:
            if (ScheduleScreen_ListJump(self, self->listIndex + 4)) {
                parts = SCHEDULE_LIST_SHOW_ALL;
                self->listMove = 2;
            }
            break;
    }

    ScheduleScreen_ListShow(self, context, parts, animName);
    if (self->unk_258 == 1) {
        self->cursorsActive = 2;
    }
    return parts != 0;
}
}
