/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Nnh/z_en_nnh.c. EnNnh_Update, in its own unit. Body as mm's but for `this`, which is
 * `self`. */
#include "game/actors/En_Nnh/z_en_nnh.h"

extern "C" {

void EnNnh_Update(Actor* thisx, PlayState* play2) {
    EnNnh* self = (EnNnh*)thisx;
    PlayState* play = play2;

    self->actionFunc(self, play);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
}
