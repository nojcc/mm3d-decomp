/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Trt2/z_en_trt2.c.
 * func_80AD3AE4 in its own unit. The body is mm's. unk_FF2 is mm's unk_3B2. */
#include "game/actors/En_Trt2/z_en_trt2.h"

extern "C" {

void func_80AD3AE4(EnTrt2* self, PlayState* play) {
    if (self->actor.world.pos.y < self->actor.home.pos.y) {
        Math_ApproachF(&self->actor.velocity.y, 0.5f, 0.2f, 0.1f);
    } else {
        self->actor.velocity.y = 0.0f;
        EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_HOVER);
        self->unk_FF2 = 4;
    }
    Actor_MoveWithGravity(&self->actor);
}
}
