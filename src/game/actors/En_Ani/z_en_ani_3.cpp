/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ani/z_en_ani.c.
 * EnAni_HangInTree, in its own unit. MM3D's: the skeleton update is FUN_004cfab0, the hanging
 * animations are indices played with FUN_0050f550, and losing balance is FUN_0046bf8c of index 1.
 * The last frame is kept as an s32 so the return is used whole. */
#include "game/actors/En_Ani/z_en_ani.h"

extern "C" {

void EnAni_HangInTree(EnAni* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->treeReachTimer > 0) {
            self->treeReachTimer--;
            if (self->treeReachTimer > 0) {
                FUN_0050f550(&self->skelAnime, ANI_ANIM_TREE_HANGING_REACH);
            } else {
                FUN_0050f550(&self->skelAnime, ANI_ANIM_TREE_HANGING);
            }
        } else if (Rand_ZeroFloat(1.0f) < 0.4f) {
            FUN_0050f550(&self->skelAnime, ANI_ANIM_TREE_HANGING_REACH);
            self->treeReachTimer = 2;
        } else {
            FUN_0050f550(&self->skelAnime, ANI_ANIM_TREE_HANGING);
        }
    }

    if (self->actor.home.rot.x != 0) {
        s32 endFrame;

        self->stateFlags |= ANI_STATE_FALLING;
        self->actionFunc = EnAni_LoseBalance;
        endFrame = FUN_00240c08(&self->skelAnime, ANI_ANIM_TREE_HANG_LOSING_BALANCE);
        FUN_0046bf8c(&self->skelAnime, ANI_ANIM_TREE_HANG_LOSING_BALANCE, 1.0f, 0.0f, endFrame, ANIMMODE_ONCE, -5.0f);
    }
}
}
