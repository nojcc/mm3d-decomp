/* armcc 5.04 b82 matched TU. */
/* FUN_00124dc8 (0x124DC8): calls FUN_0016209c on +0xC and returns 2 when FUN_001303c0 returns a value other than 0,
 * else 1. Written from the game's code. */
#include "grezzo/class_0063bc30.h"

extern "C" {

s32 FUN_001303c0(void); // 0x1303C0

s32 FUN_00124dc8(Unk124DF0* self) {
    FUN_0016209c(&self->unk_0C);
    return FUN_001303c0() ? 2 : 1;
}
}
