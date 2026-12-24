/* armcc 5.04 b82 matched TU. */
/* FUN_001b4678 (0x1B4678): a thread that, each time it is woken, runs a callback and passes the current samples of both
 * channels through FUN_001d0344, until it is told to stop. Written from the game's code. */
#include "global.h"
#include "sdk/sound.h"
#include "unk_1934a4.h"
#include "unk_voices.h"

extern "C" {

void FUN_001b4678(void* arg) {
    Unk1934A4* self = FUN_001934a4(arg);
    const u32 zero = 0;

    self->running = true;
    do {
        FUN_0017a82c(&self->start);
        if (self->callback != NULL) {
            self->callback(self->callbackArg);
        }
        FUN_001d0344(&D_007C1704, 0, D_007C1754.unk_12F0[D_007C1754.statusIndex][0]);
        FUN_001d0344(&D_007C1704, 1, D_007C1754.unk_12F0[D_007C1754.statusIndex][1]);
        // A data synchronisation barrier.
        __asm {
            MCR p15, 0, zero, c7, c10, 4
        }
        FUN_0017a900(&self->done);
    } while (self->running);
}
}
