/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bigpamet/z_en_bigpamet.c.
 * func_80A28E40, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. The rear-up is animation index 1, morphing in over 2 frames. */
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

#define EN_BIGPAMET_ANIM_REAR_UP ((struct AnimationHeader*)1)

extern "C" {

void func_80A28E40(EnBigpamet* self) {
    FUN_00515538(&self->snapperSkelAnime, EN_BIGPAMET_ANIM_REAR_UP, -2.0f);
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.speed = 0.0f;
    self->actionFunc = func_80A28E98;
}
}
