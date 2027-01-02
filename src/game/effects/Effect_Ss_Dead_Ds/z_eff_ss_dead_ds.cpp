/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_Dead_Ds/z_eff_ss_dead_ds.c and
 * .h. EffectSsDeadDs_Init. `this` is `self`. The three vectors are copied through core registers (CopyVec3f).
 * FUN_004207fc takes half of the scaled life (0x420878); mm takes half of initParams->life. */
#include "global.h"
#include "copy_vec3f.h"

#define rScale regs[0]
#define rTimer regs[1]
#define rAlpha regs[5]
#define rScaleStep regs[9]
#define rAlphaStep regs[10]
#define rHalfOfLife regs[11]

extern "C" {

// FUN_004207fc (0x4207FC): where mm has EffectSsDeadDs_Init. The life is mm's times 1.5 and rounded (0x42080C-0x420878;
// 20 fps to 30 fps).
u32 FUN_004207fc(PlayState* play, u32 index, EffectSs* self, void* initParamsx) {
    EffectSsDeadDsInitParams* initParams = (EffectSsDeadDsInitParams*)initParamsx;

    CopyVec3f(&self->pos, &initParams->pos);
    CopyVec3f(&self->velocity, &initParams->velocity);
    CopyVec3f(&self->accel, &initParams->accel);
    self->life = initParams->life * 3.0f * 0.5f + 0.5f;
    self->rScaleStep = initParams->scaleStep;
    self->rHalfOfLife = self->life / 2;
    self->rAlphaStep = initParams->alpha / self->rHalfOfLife;
    self->draw = FUN_00476158;
    self->update = FUN_004763e0;
    self->rScale = initParams->scale;
    self->rAlpha = initParams->alpha;
    self->rTimer = 0;

    return 1;
}
}
