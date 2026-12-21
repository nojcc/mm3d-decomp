/* armcc 5.04 b82 matched TU. */
/* FUN_005fc05c (0x5FC05C): clears the word at +0x500 of the object the schedule screen keeps at +0x518 when it is set
 * (callers ScheduleScreen_FillTable, ScheduleScreen_FillPerson and two more). Written from the game's code: no
 * zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk5FC05C {
    /* 0x000 */ char unk_000[0x500];
    /* 0x500 */ s32 unk_500;
} Unk5FC05C;

extern "C" {

void FUN_005fc05c(Unk5FC05C* self) {
    if (self->unk_500 != 0) {
        self->unk_500 = 0;
    }
}
}
