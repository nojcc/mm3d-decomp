/* armcc 5.04 b82 matched TU. */
/* FUN_0016e688 (0x16E688): draws the sky around a point, the view's eye in Play_Draw (0x15ECEC to 0x15ECFC). Written
 * from the game's code. */
#include "global.h"
#include "unk_198690.h"

extern "C" {

void FUN_0016e688(Unk198690* self, s32 arg1, f32 x, f32 y, f32 z) {
    FUN_00196c6c(&self->unk_0290, arg1, self->unk_440F, x, y, z);
}
}
