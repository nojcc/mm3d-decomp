/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_Kirakira/z_eff_ss_kirakira.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's 30 frames a second
 * in func_80977E6C: the two steps are scaled by 2/3 and rounded, and the drag is 29/30 (0x50C25C; mm 0.95). */
#include "global.h"

#define rRotSpeed regs[0]
#define rYaw regs[1]
#define rEnvColorA regs[9]
#define rAlphaStep regs[10]
#define rScale regs[11]
#define rLifespan regs[12]

// A step scaled to 30 frames a second and rounded
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

void func_80977F28(PlayState* play, u32 index, EffectSs* self) {
    self->rScale = self->rEnvColorA * Math_SinS((32768.0f / self->rLifespan) * self->life);
}

void func_80977E6C(PlayState* play, u32 index, EffectSs* self) {
    self->velocity.x *= 29.0f / 30.0f;
    self->velocity.z *= 29.0f / 30.0f;
    self->accel.x = Rand_CenteredFloat(0.2f);
    self->accel.z = Rand_CenteredFloat(0.2f);
    self->rEnvColorA += STEP_30FPS(self->rAlphaStep);

    if (self->rEnvColorA < 0) {
        self->rEnvColorA = 0;
        self->rAlphaStep = -self->rAlphaStep;
    } else if (self->rEnvColorA > 255) {
        self->rEnvColorA = 255;
        self->rAlphaStep = -self->rAlphaStep;
    }

    self->rYaw += STEP_30FPS(self->rRotSpeed);
}
}
