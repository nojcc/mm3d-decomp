/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_Dust/z_eff_ss_dust.c.
 * EffectSsDust_UpdateFire is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "global.h"

#define rPrimColorR regs[0]
#define rPrimColorG regs[1]
#define rPrimColorB regs[2]
#define rEnvColorR regs[4]
#define rEnvColorG regs[5]
#define rEnvColorB regs[6]
#define rTexIndex regs[8]
#define rScale regs[9]
#define rScaleStep regs[10]
#define rLifespan regs[12]

// A step scaled to 30 frames a second and rounded
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the texture comes from the life left, and the scale's step is scaled by 2/3 and rounded. 11 words off: the
// order of the last constants' loads (0x4CA0F0).
void EffectSsDust_UpdateFire(PlayState* play, u32 index, EffectSs* self) {
    self->accel.x = (Rand_ZeroOne() * 0.4f) - 0.2f;
    self->accel.z = (Rand_ZeroOne() * 0.4f) - 0.2f;

    switch (self->rTexIndex) {
        case 0:
            self->rPrimColorR = 255;
            self->rPrimColorG = 150;
            self->rPrimColorB = 0;
            self->rEnvColorR = 150;
            self->rEnvColorG = 50;
            self->rEnvColorB = 0;
            break;

        case 1:
            self->rPrimColorR = 200;
            self->rPrimColorG = 50;
            self->rPrimColorB = 0;
            self->rEnvColorR = 100;
            self->rEnvColorG = 0;
            self->rEnvColorB = 0;
            break;

        case 2:
            self->rPrimColorR = 50;
            self->rPrimColorG = 0;
            self->rPrimColorB = 0;
            self->rEnvColorR = 0;
            self->rEnvColorG = 0;
            self->rEnvColorB = 0;
            break;

        case 3:
            self->rPrimColorR = 50;
            self->rEnvColorR = self->rPrimColorG = self->rEnvColorG = self->rPrimColorB = self->rEnvColorB = 0;
            break;
    }

    self->rTexIndex = (u32)((1.0f - (f32)(self->life + 1) / self->rLifespan) * 15.0f);
    if (self->rTexIndex >= 16) {
        self->rTexIndex = 15;
    }

    self->rScale += STEP_30FPS(self->rScaleStep);
}
#endif
}
