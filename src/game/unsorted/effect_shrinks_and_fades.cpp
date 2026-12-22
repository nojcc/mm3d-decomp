/* armcc 5.04 b82 matched TU. */
/* FUN_004763e0 (0x4763E0): while an effect's life is short, steps its scale and fades its alpha, both down to 0 at the
 * least. Written from the game's code. */
#include "global.h"

#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))
#include "z3Deffect.h"

extern "C" {

void FUN_004763e0(PlayState* play, u32 index, EffectSs* self) {
    if (self->life < self->regs[11]) {
        s16 step = self->regs[9];
        self->regs[0] += STEP_30FPS(step);
        if (self->regs[0] < 0) {
            self->regs[0] = 0;
        }
        self->regs[5] -= self->regs[10];
        if (self->regs[5] < 0) {
            self->regs[5] = 0;
        }
    }
}
}
