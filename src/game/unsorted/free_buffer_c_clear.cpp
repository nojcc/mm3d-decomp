/* armcc 5.04 b82 matched TU. */
/* FUN_001350c8 (0x1350C8): frees the buffer at +0xC into the heap at +0x14, when there is one, and clears the words at
 * +4 to +0x14. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001350c8(LayoutFactory* self) {
    if (self->unk_C != NULL) {
        FUN_001dace8(self->unk_14, self->unk_C);
    }
    self->unk_4 = 0;
    self->unk_8 = 0;
    self->unk_C = NULL;
    self->unk_10 = 0;
    self->unk_14 = NULL;
}
}
