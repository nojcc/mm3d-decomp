/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's animation calls:
 * SkelAnime_Update is FUN_004cfab0, Animation_OnFrame(skel, 0.0f) is FUN_004cfac0(skel, 0.0f, 2/3), and the burrow
 * animation is an index (FUN_00515538). func_808BDC9C is static: MM3D inlines it. */
#include "game/actors/En_Dekunuts/z_en_dekunuts.h"

extern "C" {

static void func_808BDC9C(EnDekunuts* self) {
    FUN_00515538(&self->skelAnime, DEKU_SCRUB_ANIM_BURROW, -5.0f);
    self->unk_190 = 0;
    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_DOWN);
    self->actionFunc = func_808BDD54;
}

void func_808BD7D4(EnDekunuts* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3)) {
        if (self->unk_190 != 0) {
            self->unk_190--;
        }
    }

    if ((self->unk_190 == 0) || ((self->actor.xzDistToPlayer < 120.0f) && Player_GetMask(play) != PLAYER_MASK_STONE)) {
        func_808BDC9C(self);
    }
}
}
