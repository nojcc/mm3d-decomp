/* armcc 5.04 b82 matched TU. */
/* FUN_0018f094 (0x18F094): calls FUN_001bb014 with its arguments when the byte at +0x440E is set. Written from the
 * game's code. */
#include "unk_198690.h"

extern "C" {

void FUN_0018f094(Unk198690* self, s32 arg1, Vec3f* arg2, Vec3f* arg3, f32 arg4, f32 arg5) {
    if (self->unk_440E) {
        FUN_001bb014(self, arg1, arg2, arg3, arg4, arg5);
    }
}
}
