/* armcc 5.04 b82 matched TU. */
/* Two Grezzo functions of the Bombers' Notebook's ScheduleScreen (include/z3Dschedule.h) with no mm counterpart and
 * no assert string to name their file: FUN_005aa0a0 finds which of its nine unk_07C entries holds an id, and
 * FUN_005aa648 clears all nine. */
#include "global.h"

extern "C" {

s32 FUN_005aa0a0(ScheduleScreen* self, u8 id) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (self->unk_07C[i]->unk_178 == id) {
            return i;
        }
    }
    return -1;
}

void FUN_005aa648(ScheduleScreen* self) {
    s32 i;

    for (i = 0; i < 9; i++) {
        self->unk_07C[i]->unk_178 = 0xFF;
        self->unk_07C[i]->unk_179 = 0;
    }
}
}
