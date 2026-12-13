/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sc_Ruppe/z_en_sc_ruppe.c.
 * func_80BD6A8C. `this` is `self`.
 * MM3D's: the rupee amounts are the s16 table sRupeeInfo, and the get sound already includes SFX_FLAG. */
#include "game/actors/En_Sc_Ruppe/z_en_sc_ruppe.h"

#define NA_SE_SY_GET_RUPY 0x100076F

extern "C" {

void func_80BD6A8C(EnScRuppe* self, PlayState* play) {
    if (self->collider.base.ocFlags1 & OC1_HIT) {
        self->ruppeDisplayTime = 0;
        self->actor.gravity = 0.0f;
        Actor_PlaySfx(&self->actor, NA_SE_SY_GET_RUPY);
        Rupees_ChangeBy(sRupeeInfo[self->ruppeIndex]);
        self->actionFunc = func_80BD6B18;
    }
    self->actor.shape.rot.y += 0x1F4;
    Actor_MoveWithGravity(&self->actor);
}
}
