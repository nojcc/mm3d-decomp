/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Akindonuts/z_en_akindonuts.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and for the animation
 * change, which in MM3D goes through FUN_00315444 rather than SubS_ChangeAnimationByInfoS;
 * MM3D sets the velocity before unk_34C and tests the height the other way round. */
#include "game/actors/En_Akindonuts/z_en_akindonuts.h"

extern "C" {

void func_80BEF9F0(EnAkindonuts* self, PlayState* play) {
    self->unk_352 += self->unk_362;
    if (self->unk_34C >= 1.0f) {
        self->actor.velocity.y = 5.0f;
        self->unk_34C = 1.0f;
    } else {
        self->actor.velocity.y = 5.0f;
        self->unk_34C += 0.1f;
    }

    if (self->actor.world.pos.y > (self->actor.home.pos.y + 200.0f)) {
        Math_ApproachF(&self->actor.velocity.y, 0.0f, 0.2f, 1.0f);
        self->animIndex = ENAKINDONUTS_ANIM_10;
        FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, self->animIndex);
        if (ENAKINDONUTS_GET_3(&self->actor) == ENAKINDONUTS_3_2) {
            self->unk_32C |= 0x2;
        }
        self->unk_356 = 0;
        self->actionFunc = func_80BEFAF0;
    }
}
}
