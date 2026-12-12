/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dg/z_en_dg.c.
 * EnDg_Fall, with EnDg_PlaySfxBark inlined. Function bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. MM3D's Animation_OnFrame is FUN_0022dc60 with its 2/3 step. */
#include "game/actors/En_Dg/z_en_dg.h"

extern "C" {

static void EnDg_PlaySfxBark(EnDg* self, f32 frame) {
    if (FUN_0022dc60(&self->skelAnime, frame, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_BARK);
    }
}

void EnDg_Fall(EnDg* self, PlayState* play) {
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_RUN);
        self->actionFunc = EnDg_IdleMove;
    }

    Actor_MoveWithGravity(&self->actor);
    EnDg_PlaySfxBark(self, 3.0f);
}
}
