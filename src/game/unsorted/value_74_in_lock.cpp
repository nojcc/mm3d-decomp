/* armcc 5.04 b82 matched TU. */
/* FUN_00146004 (0x146004): under the lock, the word at +0x74 while the object is on, 0 before its byte at +0x51 is set,
 * or -1. Written from the game's code. */
#include "unk_146004.h"

extern "C" {

s32 FUN_00146004(Unk146004* self) {
    Unk146004Lock lock;

    if (!self->unk_000C || !self->unk_1C18) {
        return -1;
    }
    if (!self->unk_0051) {
        return 0;
    }
    return self->unk_0074;
}
}
