/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Thiefbird/z_en_thiefbird.c.
 * func_80C11538, in its own unit so the matched functions in z_en_thiefbird.cpp stay as they are.
 * `this` is `self`. The fly is animation index 2, and unk_18E is 90, mm's 60 scaled by 3/2. */
#include "game/actors/En_Thiefbird/z_en_thiefbird.h"

#define EN_THIEFBIRD_ANIM_FLY ((struct AnimationHeader*)2)

extern "C" {

void func_80C11538(EnThiefbird* self) {
    Animation_MorphToLoop(&self->skelAnime, EN_THIEFBIRD_ANIM_FLY, -4.0f);
    self->unk_18E = 90;
    self->collider.base.acFlags |= AC_ON;
    self->actionFunc = func_80C11590;
}
}
