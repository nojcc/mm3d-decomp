/* armcc 5.04 b82 matched TU. */
/* FUN_001b2cf8 (0x1B2CF8): passes its arguments to FUN_001c5ba0 or FUN_001c5ae8. Written from the game's code. */
#include "global.h"
#include "unk_198690.h"

extern "C" {

void FUN_001b2cf8(Unk198690* self, s32 arg1, Vec3f* arg2, s32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    if (self->unk_440E) {
        if (arg6 != 0) {
            FUN_001c5ba0(self, arg1, arg2, arg3, arg4, arg5);
        } else {
            FUN_001c5ae8(self, arg1, arg2, arg3, arg4, arg5);
        }
    } else if (self->unk_0000.unk_1EE != 0 && arg6 != 0) {
        FUN_001c5ba0(self, arg1, arg2, arg3, arg4, arg5);
    }
}
}
