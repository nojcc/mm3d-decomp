/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Sisters/z_en_po_sisters.c.
 * FUN_00379a28 (0x379A28) is mm's EnPoSisters_SetupSpinAttack and FUN_00275684 (0x275684) its EnPoSisters_SpinAttack.
 * `this` is `self`. MM3D's: unk_288 is 0 where mm's type is POE_SISTERS_TYPE_MEG (0x379A40, 0x275728); spinTimer starts
 * at 8, mm's 5 (0x379A6C); the animation is an index (0x379A5C); the turn is 2/3 of mm's a frame (0x2756D0 to
 * 0x2756E8). FUN_004cfab0 is SkelAnime_Update, FUN_004cfac0 Animation_OnFrame with a step of 2.0f / 3.0f, and
 * FUN_00414658 EnPoSisters_MegCloneVanish. FUN_002c315c (z_en_po_sisters_2.cpp) is called out of line (0x27574C), so
 * this is a unit of its own. armlink puts SkelAnime_GetEndFrame's load in place of its call (0x2756CC).
 * FUN_00252660 (0x252660) is mm's EnPoSisters_SpinUp, with FUN_00379a28 inlined. MM3D's: the turn and the timer in it
 * are scaled to 30 fps (STEP_30FPS, 0x2526B0 to 0x2527C0); the sounds are at 27 and 11, mm's 18 and 7 (0x252830); the
 * end frame is SkelAnime_GetEndFrame's, whose load armlink puts in place of its call (0x25268C, 0x2526F4, 0x252760).
 * The color.a test with its two collider writes, which mm has in EnPoSisters_SetupSpinUp, is here, once half of the
 * timer's start value is left (0x2527D0 to 0x25282C). */
#include "game/actors/En_Po_Sisters/z_en_po_sisters.h"

extern "C" {

void FUN_00379a28(EnPoSisters* self) {
    self->actor.speed = 5.0f;
    if (self->unk_288 == 0) {
        self->collider.base.colMaterial = COL_MATERIAL_METAL;
        self->collider.base.acFlags |= AC_HARD;
        Animation_MorphToLoop(&self->skelAnime, 0, -5.0f);
    }

    self->spinTimer = 8;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->poSisterFlags |= POE_SISTERS_FLAG_MATCH_PLAYER_HEIGHT;
    self->actionFunc = FUN_00275684;
}

void FUN_00275684(EnPoSisters* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3.0f)) {
        DECR(self->spinTimer);
    }

    self->actor.shape.rot.y += (s32)(1152.0f * SkelAnime_GetEndFrame(&self->skelAnime) * 2.0f / 3.0f);

    if (self->spinTimer == 0) {
        s16 rotY = self->actor.shape.rot.y - self->actor.world.rot.y;

        if (ABS_ALT(rotY) < 0x1000) {
            if (self->unk_288 != 0) {
                self->collider.base.colMaterial = COL_MATERIAL_HIT3;
                self->collider.base.acFlags &= ~AC_HARD;
                FUN_002c315c(self);
            } else {
                Actor_PlaySfx(&self->actor, 0x1000557);
                FUN_00414658(self, play);
            }
        }
    }

    if (FUN_004cfac0(&self->skelAnime, 1.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_PO_ROLL);
    }
}

// 0x252660
void FUN_00252660(EnPoSisters* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    DECR(self->spinupTimer);
    self->actor.shape.rot.y += STEP_30FPS(
        ((s32)((SkelAnime_GetEndFrame(&self->skelAnime) + 1.0f) * 3.0f) - STEP_30FPS(self->spinupTimer)) * 0x180);

    if ((self->spinupTimer == (s32)((FUN_00240c0c(&self->skelAnime, 0) + 1) * 3 * 3.0f / 2.0f + 0.5f) / 2) &&
        (self->color.a != 0)) {
        self->collider.base.colMaterial = COL_MATERIAL_METAL;
        self->collider.base.acFlags |= AC_HARD;
    }

    if ((self->spinupTimer == 27) || (self->spinupTimer == 11)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_PO_ROLL);
    } else if (self->spinupTimer == 0) {
        FUN_00379a28(self);
    }
}
}
