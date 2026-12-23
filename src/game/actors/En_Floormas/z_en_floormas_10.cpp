/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * func_808D0D70, with func_808D0F50 and func_808D0ECC inlined. `this` is `self`. The skeleton update is FUN_004cfab0
 * and Animation_OnFrame is FUN_004cfac0 with a step of 2/3. */
#include "game/actors/En_Floormas/z_en_floormas.h"

#define NA_SE_EN_FALL_WALK 0x10004FC

extern "C" {

static void func_808D0F50(EnFloormas* self) {
    self->unk_18E = 0;
    self->actor.speed = 5.0f;
    FUN_004f7144(&self->skelAnime, 3.0f);
    self->actionFunc = func_808D0F80;
}

static void func_808D0ECC(EnFloormas* self) {
    FUN_0050f550(&self->skelAnime, FLOORMAS_ANIM_STAND_UP);
    self->actionFunc = FUN_002c6870;
    self->actor.speed = 0.0f;
}

void func_808D0D70(EnFloormas* self, PlayState* play) {
    s32 onAnimFirstFrame;

    FUN_004cfab0(&self->skelAnime);
    onAnimFirstFrame = FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3);
    if (onAnimFirstFrame && (self->unk_18E != 0)) {
        self->unk_18E--;
    }

    if (onAnimFirstFrame || FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3) ||
        FUN_004cfac0(&self->skelAnime, 24.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 36.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FALL_WALK);
    }

    if ((self->actor.xzDistToPlayer < 320.0f) && Actor_IsFacingPlayer(&self->actor, 0x4000)) {
        func_808D0F50(self);
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->unk_190 = self->actor.wallYaw;
        func_808D108C(self);
    } else if ((self->actor.xzDistToPlayer < 400.0f) && !Actor_IsFacingPlayer(&self->actor, 0x4000)) {
        self->unk_190 = self->actor.yawTowardsPlayer;
        func_808D108C(self);
    } else if (self->unk_18E == 0) {
        func_808D0ECC(self);
    }
}
}
