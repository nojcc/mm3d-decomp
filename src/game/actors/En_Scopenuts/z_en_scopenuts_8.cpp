/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Scopenuts/z_en_scopenuts.c.
 * func_80BCBF0C is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Scopenuts/z_en_scopenuts.h"

extern "C" {

// A step scaled to 30 frames a second and rounded
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

#ifdef NON_MATCHING
// MM3D's: the steps are scaled by 2/3, the speed is set before unk_368 (0x32FB1C), the heights are compared the other
// way round (0x32FB48), and the animation is passed as it was stored (0x32FB70). 11 words off: the registers of the
// rounded step (0x32FACC).
void func_80BCBF0C(EnScopenuts* self, PlayState* play) {
    self->unk_340 += STEP_30FPS(self->unk_34C);

    if (self->unk_368 >= 1.0f) {
        self->actor.velocity.y = 5.0f;
        self->unk_368 = 1.0f;
    } else {
        self->actor.velocity.y = 5.0f;
        self->unk_368 += 2.0f / 30.0f;
    }

    if (self->actor.world.pos.y > self->actor.home.pos.y + 50.0f) {
        Math_ApproachF(&self->actor.velocity.y, 0.0f, 0.2f, 1.0f);
        self->animIndex = 10;
        FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, self->animIndex);
        self->unk_328 |= 2;
        self->unk_36E = 0;
        self->actionFunc = func_80BCBFFC;
    }
}
#endif
}
