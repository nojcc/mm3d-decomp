/* armcc 5.04 b82 matched TU. */
/* FUN_002cf5b0 (0x2CF5B0): sets the function at +0x70C to FUN_002cf530 when event flag 3, 0x08 is set. FUN_0038250c
 * (0x38250C): sets the function at +0x70C to FUN_002cf530 and the one at +0x144 to FUN_00464170 when event flag 3,
 * 0x08 is set. Written from the game's code. */
#include "unk_2cf530.h"

extern "C" {

void FUN_002cf5b0(Unk2CF530* self) {
    if (gCommonData.save.eventInf[3] & 8) {
        self->actionFunc = FUN_002cf530;
    }
}

void FUN_00464170(Actor* thisx, PlayState* play); // 0x464170, not read yet

void FUN_0038250c(Unk2CF530* self) {
    if (gCommonData.save.eventInf[3] & 8) {
        self->actionFunc = FUN_002cf530;
        self->actor.draw = FUN_00464170;
    }
}
}
