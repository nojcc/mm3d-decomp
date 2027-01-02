/* armcc 5.04 b82 matched TU. */
/* FUN_004f2950 (0x4F2950): drifts an effect at random, with its alpha going up and down. Written from the game's code;
 * Effect_Ss_Kirakira sets it where mm sets func_80977DB4. regs 0, 1, 9 and 10 are mm's rRotSpeed, rYaw, rEnvColorA and
 * rAlphaStep. */
#include "global.h"

extern "C" {

void FUN_004f2950(PlayState* play, u32 index, EffectSs* self) {
    self->accel.x = Rand_ZeroOne() * 0.4f - 0.2f;
    self->accel.z = Rand_ZeroOne() * 0.4f - 0.2f;
    self->regs[9] += STEP_30FPS(self->regs[10]);
    if (self->regs[9] < 0) {
        self->regs[9] = 0;
        self->regs[10] = -self->regs[10];
    } else if (self->regs[9] > 255) {
        self->regs[9] = 255;
        self->regs[10] = -self->regs[10];
    }
    self->regs[1] += STEP_30FPS(self->regs[0]);
}
}
