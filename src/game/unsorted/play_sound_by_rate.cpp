/* armcc 5.04 b82 matched TU. */
/* FUN_004072a8 (0x4072A8): plays a sound at a volume lowered by the rate, which is at most 1. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_004072a8(Vec3f* pos, u32 sfxId, u8 volume, f32 rate) {
    if (rate > 1.0f) {
        rate = 1.0f;
    }

    FUN_001aed18(pos, sfxId, (u8)(volume - (u32)(rate * volume)));
    FUN_00224794(pos, sfxId, rate, 1.0f);
}
}
