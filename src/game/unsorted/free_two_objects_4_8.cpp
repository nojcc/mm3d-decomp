/* armcc 5.04 b82 matched TU. */
/* FUN_0017e448 (0x17E448): destroys the animation player and the target it owns and gives them back to the heap
 * D_0072F7F0. Written from the game's code. */
#include "global.h"
#include "unk_17e3c4.h"

extern "C" {

void FUN_0017e448(Unk17E3C4* self) {
    if (self->player != NULL) {
        self->player->~AnimPlayer();
        FUN_001dace8(D_0072F7F0, self->player);
        self->player = NULL;
    }
    if (self->target != NULL) {
        FUN_00194e44(self->target);
        FUN_001dace8(D_0072F7F0, self->target);
        self->target = NULL;
    }
}
}
