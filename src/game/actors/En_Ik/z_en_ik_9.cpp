/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ik/z_en_ik.c.
 * EnIk_RunTowardsPlayer and EnIk_WalkTowardsPlayer. `this` is `self`; FUN_00333f3c is EnIk_ChooseAttack, and
 * FUN_0022dc60 is Animation_OnFrame with a step of 2 / 3 (0x53FDD4, 0x5738C8). MM3D's: against a wall the enemy turns
 * to the player where mm turns it along the wall, and keeps that yaw in unk_E86 for the 30 frames of unk_E84, or until
 * it leaves the wall (0x53FE18 to 0x53FE90, 0x573918 to 0x573984). The walk's steps are heard on the last frame and on
 * 11, mm's 0 and 16 (0x5738B8, 0x5739D4). */
#include "game/actors/En_Ik/z_en_ik.h"

extern "C" {

void EnIk_RunTowardsPlayer(EnIk* self, PlayState* play) {
    s16 yawDiff;

    SkelAnime_Update(&self->skelAnime);
    if (FUN_0022dc60(&self->skelAnime, 2.0f, 2.0f / 3.0f) || FUN_0022dc60(&self->skelAnime, 9.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_IRONNACK_WALK);
    }
    yawDiff = self->actor.wallYaw - self->actor.shape.rot.y;
    if (self->unk_E84 != 0) {
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->unk_E86, 0x4B0);
        self->unk_E84--;
        if (!(self->actor.bgCheckFlags & BGCHECKFLAG_WALL)) {
            self->unk_E84 = 0;
        }
    } else if ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) && (ABS_ALT(yawDiff) >= 0x4000)) {
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x4B0);
        self->unk_E84 = 30;
        self->unk_E86 = self->actor.yawTowardsPlayer;
    } else {
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x4B0);
    }
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (!EnIk_IsChangingAction(self, play)) {
        FUN_00333f3c(self);
    }
}

void EnIk_WalkTowardsPlayer(EnIk* self, PlayState* play) {
    s16 yawDiff;

    SkelAnime_Update(&self->skelAnime);
    if (FUN_0022dc60(&self->skelAnime, SkelAnime_GetEndFrame(&self->skelAnime), 2.0f / 3.0f) ||
        FUN_0022dc60(&self->skelAnime, 11.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_IRONNACK_WALK);
    }
    yawDiff = self->actor.wallYaw - self->actor.shape.rot.y;
    if (self->unk_E84 != 0) {
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->unk_E86, 0x320);
        self->unk_E84--;
        if (!(self->actor.bgCheckFlags & BGCHECKFLAG_WALL)) {
            self->unk_E84 = 0;
        }
    } else if ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) && (ABS_ALT(yawDiff) >= 0x4000)) {
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x320);
        self->unk_E84 = 30;
        self->unk_E86 = self->actor.yawTowardsPlayer;
    } else {
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x320);
    }
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (!EnIk_IsChangingAction(self, play)) {
        FUN_00333f3c(self);
    }
}
}
