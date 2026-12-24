/* armcc 5.04 b82 matched TU. */
/* FUN_00115770 (0x115770): sets up the lock and event FUN_00124df0 ends a thread with, and the two callbacks on them.
 * Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063bc30.h"
#include "unk_6a3e14.h"

extern "C" {

bool FUN_00115770(Unk124DF0* self, void* thread, void* arg) {
    self->unk_14 = thread;
    FUN_0013c6ac(&self->lock);
    FUN_0017a7f8(&self->unk_0C, true);
    FUN_0017a900(&self->unk_0C);
    FUN_00123838((Unk6A3E14Func)FUN_00124dc8, self);
    FUN_00123770((Unk6A3E14Func)FUN_00124dc0, self);
    FUN_00124784(arg);
    if (FUN_001246b8() || FUN_0012384c()) {
        self->lock.count = -1;
        return false;
    }
    self->unk_18 = NULL;
    return true;
}
}
