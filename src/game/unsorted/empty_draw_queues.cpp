/* armcc 5.04 b82 matched TU. */
/* FUN_0011644c (0x11644C): once the draw manager's queues exist, empties them, moves on to its other command list and
 * starts it over, leaving the list that was bound bound. Written from the game's code. */
#include "global.h"
#include "unk_6b35b0.h"

extern "C" {

void FUN_0011644c(Unk6B35B0* self) {
    s32 i;
    u32 bound;

    if (self->heap) {
        for (i = 0; i < 6; i++) {
            FUN_00126b3c(self->queues[i]);
            self->drawn[i].unk_0 = 0;
            self->drawn[i].used = 0;
            self->drawn[i].unk_8 = 0;
            self->drawn[i].unk_C = 0;
        }
        self->numQueued = 0;
        self->cmdlistIndex = 1 - self->cmdlistIndex;
        FUN_00136c28(0x207, &bound);
        nngxBindCmdlist(self->cmdlists[self->cmdlistIndex]);
        FUN_00136b5c();
        nngxBindCmdlist(bound);
    }
}
}
