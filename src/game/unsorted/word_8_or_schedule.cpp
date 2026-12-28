/* armcc 5.04 b82 matched TU. */
/* FUN_00135f20 (0x135F20): whether the schedule screen's word at +8 is set, or else the file of FUN_0018efd0's
 * schedule data. FUN_0012c60c (0x12C60C): while that holds, calls FUN_0013ba44 on the schedule data when its file is
 * set, and once it no longer holds calls FUN_00139c80, FUN_0013ae34, FUN_0013a940 and FUN_0013a16c. The test is
 * inlined there. Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_00135f20(ScheduleScreen* self) {
    if (self->unk_008 != 0) {
        return true;
    }
    if (*(u32*)FUN_0018efd0() != 0) {
        return true;
    }
    return false;
}

void FUN_0012c60c(ScheduleScreen* self) {
    if (FUN_00135f20(self)) {
        if (FUN_0018efd0()->file != NULL) {
            FUN_0013ba44(FUN_0018efd0());
        }
        if (!FUN_00135f20(self)) {
            FUN_00139c80(self);
            FUN_0013ae34(self);
            FUN_0013a940(self);
            FUN_0013a16c(self);
        }
    }
}
}
