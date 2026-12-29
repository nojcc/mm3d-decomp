/* armcc 5.04 b82 matched TU. */
/* FUN_001c5ba0 (0x1C5BA0): calls FUN_001cd704 with its arguments and two zeros. Written from the game's code. */
#include "global.h"
#include "unk_198690.h"

extern "C" {

void FUN_001c5ba0(Unk198690* self, s32 arg1, Vec3f* arg2, s32 arg3, f32 arg4, f32 arg5) {
    FUN_001cd704(self, arg1, arg2, 0, arg4, arg5, 0, arg3);
}
}
