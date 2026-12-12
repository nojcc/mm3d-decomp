/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_K_Fire/z_eff_ss_k_fire.c.
 * EffectSsKFire_Update. `this` is `self`. The scale grows by 3 a frame, mm's 4, and the alpha falls by 7, mm's 10. */
#include "global.h"

#define rAlpha regs[0]
#define rType regs[3]
#define rYScale regs[4]
#define rXZScale regs[5]
#define rScaleMax regs[6]

extern "C" {

void EffectSsKFire_Update(PlayState* play, u32 index, EffectSs* self) {
    if (self->rXZScale < self->rScaleMax) {
        self->rXZScale += 3;
        self->rYScale += 3;

        if (self->rXZScale > self->rScaleMax) {
            self->rXZScale = self->rScaleMax;

            if (self->rType != 3) {
                self->rYScale = self->rScaleMax;
            }
        }
    } else if (self->rAlpha > 0) {
        self->rAlpha -= 7;
        if (self->rAlpha <= 0) {
            self->rAlpha = 0;
            self->life = 0;
        }
    }

    if (self->rType == 3) {
        self->rYScale++;
    }
}
}
