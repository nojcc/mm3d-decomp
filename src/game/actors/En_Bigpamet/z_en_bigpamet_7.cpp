/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigpamet/z_en_bigpamet.c.
 * func_80A283A0, in its own unit so the matched functions that inline their own setups are left alone.
 * `this` is `self`. The rear-up animation is index 1, through FUN_00515538. */
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

extern "C" {

void func_80A283A0(EnBigpamet* self, PlayState* play) {
    SkelAnime_Update(&self->snapperSkelAnime);
    if (self->actor.parent->params == GEKKO_ON_SNAPPER) {
        FUN_00515538(&self->snapperSkelAnime, (struct AnimationHeader*)1, -2.0f);
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.speed = 0.0f;
        self->actionFunc = func_80A28E98;
    }
}
}
