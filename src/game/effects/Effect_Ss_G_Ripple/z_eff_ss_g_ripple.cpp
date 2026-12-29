/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_G_Ripple/z_eff_ss_g_ripple.c.
 * EffectSsGRipple_Update as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the alpha: MM3D has
 * one, regs[3], which is 255 * life / regs[6] (0x4E99C0 to 0x4E99FC), where mm steps the alphas of two colours toward
 * 0. regs[6] is the life without the delay (0x475140). The delay and the collision's index are regs[4] and regs[5]
 * (0x4E9968, 0x4E9974), regs[11] and regs[12] in mm. primAlpha is mm's local. */
#include "global.h"

#define rWaterBoxNum regs[0]
#define rRadius regs[1]
#define rRadiusMax regs[2]
#define rLifespan regs[4]
#define rBgId regs[5]

extern "C" {

void EffectSsGRipple_Update(PlayState* play, u32 index, EffectSs* self) {
    f32 radius;
    f32 primAlpha;
    WaterBox* waterBox;
    s32 bgId;

    self->rWaterBoxNum = FUN_004c0db8(play, &play->colCtx, &self->pos, 3.0f, &waterBox, &bgId);
    self->rBgId = bgId;

    if (DECR(self->rLifespan) == 0) {
        radius = self->rRadius;
        Math_SmoothStepToF(&radius, self->rRadiusMax, 0.2f, 30.0f, 1.0f);
        self->rRadius = radius;

        primAlpha = (self->life * 255.0f) / self->regs[6];
        self->regs[3] = primAlpha;
    }
}
}
