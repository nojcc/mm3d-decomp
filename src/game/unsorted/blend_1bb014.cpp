/* armcc 5.04 b82 matched TU. */
/* FUN_001bb014 (0x1BB014): calls FUN_001c5bc4 once when the object's two numbers are the same, or once for each with
 * its last argument divided between them. Written from the game's code: no zeldaret counterpart. */
#include "unk_198690.h"

extern "C" {

void FUN_001bb014(Unk198690* self, s32 arg1, Vec3f* arg2, Vec3f* arg3, f32 arg4, f32 arg5) {
    if (self->unk_0000.unk_000 == self->unk_0000.unk_002) {
        FUN_001c5bc4(self, arg1, arg2, arg3, arg4, arg5, self->unk_0000.unk_000, 0);
    } else {
        FUN_001c5bc4(self, arg1, arg2, arg3, arg4, (1.0f - self->unk_0000.unk_004) * arg5, self->unk_0000.unk_000, 0);
        FUN_001c5bc4(self, arg1, arg2, arg3, arg4, self->unk_0000.unk_004 * arg5, self->unk_0000.unk_002, 1);
    }
}
}
