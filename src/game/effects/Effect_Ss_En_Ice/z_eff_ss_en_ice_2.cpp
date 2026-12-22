/* armcc 5.04 b82 matched TU. */
/* EffectSsEnIce_Update (0x4F3984): slows an ice effect's roll, 2/3 as much a frame as the N64's. Written from the
 * game's code. */
#include "global.h"

#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))
#include "z3Deffect.h"

extern "C" {

void EffectSsEnIce_Update(PlayState* play, u32 index, EffectSs* self) {
    s16 speed = self->regs[3];
    self->regs[2] += STEP_30FPS(speed);
}
}
