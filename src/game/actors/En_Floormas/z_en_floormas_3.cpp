/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * func_808D1C1C in its own unit: z_en_floormas.cpp inlines its statics. func_808D1D0C is inlined.
 * The skeleton update is FUN_004cfab0, and each Animation_OnFrame is FUN_004cfac0 with 2/3.
 * The walk is FUN_0051719c of index 7 at 4.5. */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

#ifdef NON_MATCHING
// 10 off, one word short (73 vs 74). Comparing actionFunc with this function is a sub from pc; the game
// loads its address from the pool. func_808D1D0C is written out because a static call of it stayed a tail call.
void func_808D1C1C(EnFloormas* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (self->unk_194 != 0) {
        self->unk_194--;
    }

    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 18.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FLOORMASTER_SM_WALK);
    }

    if (self->unk_194 == 0) {
        // func_808D1D0C, written out: a static call of it stayed a tail call.
        if (self->actionFunc != func_808D1C1C) {
            FUN_0051719c(&self->skelAnime, FLOORMAS_ANIM_WALK, 4.5f);
        }
        self->actor.speed = 5.0f;
        self->actionFunc = func_808D1D6C;
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->unk_190 = self->actor.wallYaw;
        func_808D108C(self);
    } else if (self->actor.xzDistToPlayer < 120.0f) {
        Math_ScaledStepToS(&self->actor.shape.rot.y, BINANG_ROT180(self->actor.yawTowardsPlayer), 0x38E);
    }
}
#endif
}
