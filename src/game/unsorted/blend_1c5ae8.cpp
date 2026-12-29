/* armcc 5.04 b82 matched TU. */
/* FUN_001c5ae8 (0x1C5AE8): calls FUN_001cd3d4 once when the object's two numbers are the same, or once for each with
 * arg5 divided between them, as FUN_001bb014 does with FUN_001c5bc4. Written from the game's code. */
#include "global.h"
#include "unk_198690.h"

extern "C" {

void FUN_001c5ae8(Unk198690* self, s32 arg1, Vec3f* arg2, s32 arg3, f32 arg4, f32 arg5) {
    if (self->unk_0000.unk_000 == self->unk_0000.unk_002) {
        FUN_001cd3d4(self, arg1, arg2, self->unk_0000.unk_000, arg4, arg5, 0, arg3);
    } else {
        FUN_001cd3d4(self, arg1, arg2, self->unk_0000.unk_000, arg4, (1.0f - self->unk_0000.unk_004) * arg5, 0, arg3);
        FUN_001cd3d4(self, arg1, arg2, self->unk_0000.unk_002, arg4, self->unk_0000.unk_004 * arg5, 1, arg3);
    }
}
}
