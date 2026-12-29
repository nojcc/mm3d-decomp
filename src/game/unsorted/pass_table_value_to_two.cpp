/* armcc 5.04 b82 matched TU. */
/* FUN_001b6714 (0x1B6714): passes each shown object's table value to it. Written from the game's code. */
#include "global.h"
#include "unk_168050.h"

extern "C" {

void FUN_001b6714(Unk168050* self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->unk_18[i] && self->unk_00[i]->unk_2C8 != 0) {
            FUN_001b3074(self->unk_00[i], D_0061D3E4[i].unk_014);
        }
    }
}
}
