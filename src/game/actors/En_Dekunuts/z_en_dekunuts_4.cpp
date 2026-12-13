/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c. func_808BE358.
 * `this` is `self`. func_808BE484 is inlined.
 * MM3D's: the skeleton update is FUN_004cfab0, and the die animation is FUN_0050f550 of index 3. */
#include "game/actors/En_Dekunuts/z_en_dekunuts.h"

extern "C" {

void func_808BE4D4(EnDekunuts* self, PlayState* play);

void func_808BE358(EnDekunuts* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 1.0f);
    if (FUN_004cfab0(&self->skelAnime)) {
        FUN_0050f550(&self->skelAnime, DEKU_SCRUB_ANIM_DIE);
        self->actionFunc = func_808BE4D4;
        self->actor.speed = 0.0f;
        Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_DEAD);
    }
}
}
