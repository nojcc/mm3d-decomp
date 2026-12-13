/* armcc 5.04 b82. NON_MATCHING: see EffectSsDFire_Update. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/effects/ovl_Effect_Ss_D_Fire/z_eff_ss_d_fire.c. EffectSsDFire_Update.
 * `this` is `self`.
 * MM3D's: the texture index wraps at 16, both steps use the 30fps step, and the object check is inlined
 * for object 10 (OBJECT_DODONGO). */
#include "global.h"

#define rScale regs[0]
#define rTexIndex regs[1]
#define rAlpha regs[5]
#define rAlphaStep regs[6]
#define rFadeDelay regs[7]
#define rScaleStep regs[8]
#define rObjectSlot regs[9]

#define OBJECT_DODONGO 10

// mm's per-frame step, scaled to 30 fps (CONTRIBUTING: ungrouped, so it multiplies by 2 and then by 1/3).
#define STEP_30(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

#ifdef NON_MATCHING
// 17 off, same length. self stays in r4 from the entry, where the game keeps it in r2 until the object check.
void EffectSsDFire_Update(PlayState* play, u32 index, EffectSs* self) {
    self->rTexIndex = (self->rTexIndex + 1) & 0xF;
    self->rScale += STEP_30(self->rScaleStep);
    if (self->life < self->rFadeDelay) {
        self->rAlpha -= STEP_30(self->rAlphaStep);
        if (self->rAlpha < 0) {
            self->rAlpha = 0;
            self->life = -1;
        }
    }
    if (((self->rObjectSlot = Object_GetSlot(&play->objectCtx, OBJECT_DODONGO)) < 0) ||
        !Object_IsLoaded(&play->objectCtx, self->rObjectSlot)) {
        self->life = -1;
        self->draw = NULL;
    }
}
#endif
}
