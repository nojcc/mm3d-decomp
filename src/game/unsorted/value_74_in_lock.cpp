/* armcc 5.04 b82 matched TU. */
/* FUN_00146004 (0x146004): under the lock, the word at +0x74 while the object is on, 0 before its byte at +0x51 is set,
 * or -1. Written from the game's code. */
#include "unk_146004.h"

extern "C" {

s32 FUN_00146004(Unk63B5F4* self) {
    Unk146004Lock lock;

    if (!self->unk_0C || !self->tracks[0].unk_00) {
        return -1;
    }
    if (!self->unk_51) {
        return 0;
    }
    return self->unk_74;
}
}
