/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Pamera/z_en_pamera.c. func_80BD8CCC, in its own unit. `this` is `self`. The stores are
 * in Grezzo's order, not mm's. */
#include "game/actors/En_Pamera/z_en_pamera.h"

extern "C" {

void func_80BD8CCC(EnPamera* self) {
    self->actor.speed = 0.0f;
    self->hideInisdeTimer = 0;
    self->animIndex = 3;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnPameraAnimationInfo, self->animIndex);
    self->actionFunc = func_80BD8D1C;
}
}
