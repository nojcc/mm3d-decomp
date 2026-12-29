/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigslime/z_en_bigslime.c.
 * EnBigslime_CheckVtxWallBoundaries. MM3D's differences: the vertices are floats in the actor, each has a second copy,
 * and the vertex pointers never move on, so every pass of the loop checks the first vertex (a bug of MM3D's).
 * EnBigslime_DamageGekko's timer is capped at 15 (0x2798F8), mm's 10 at 30 frames a second. FUN_004ae710 is mm's
 * EnBigslime_SetupCutscene.
 * EnBigslime_ThrowMinislime, with EnBigslime_GekkoSfxOutsideBigslime (static: MM3D inlines it): Animation_OnFrame at
 * frame 27 is FUN_004cfac0 at 40.5 and 2/3 speed (0x3BCA68), and EnBigslime_SetupJumpGekko is FUN_0037ca7c
 * (0x3BCAC8), whose jump timer is 150 (mm's 100).
 * EnBigslime_FrozenFall: unchanged; FUN_0040d554 is mm's EnBigslime_BreakIntoMinislime. */
#include "game/actors/En_Bigslime/z_en_bigslime.h"
#include "game/actors/En_Minislime/z_en_minislime.h"

extern "C" {

void EnBigslime_CheckVtxWallBoundaries(EnBigslime* self) {
    Vec3f* dynamicVtx = self->dynamicVtx[self->dynamicVtxState];
    Vec3f* dynamicVtxCopy = self->unk_4DA0[self->dynamicVtxState];
    s32 i;

    for (i = 0; i < BIGSLIME_NUM_VTX; i++) {
        s32 collisionCounter = 0;
        f32 vtxX = dynamicVtx->x * self->actor.scale.x;
        f32 vtxZ = dynamicVtx->z * self->actor.scale.z;

        vtxX = self->actor.world.pos.x + vtxX;
        if (vtxX > GBT_ROOM_5_MAX_X) {
            collisionCounter = 1;
            dynamicVtxCopy->x = dynamicVtx->x = (GBT_ROOM_5_MAX_X - self->actor.world.pos.x) / self->actor.scale.x;
        } else if (vtxX < GBT_ROOM_5_MIN_X) {
            collisionCounter = 1;
            dynamicVtxCopy->x = dynamicVtx->x = (GBT_ROOM_5_MIN_X - self->actor.world.pos.x) / self->actor.scale.x;
        }

        vtxZ = self->actor.world.pos.z + vtxZ;
        if (vtxZ > GBT_ROOM_5_MAX_Z) {
            collisionCounter++;
            dynamicVtxCopy->z = dynamicVtx->z = (GBT_ROOM_5_MAX_Z - self->actor.world.pos.z) / self->actor.scale.z;
        } else if (vtxZ < GBT_ROOM_5_MIN_Z) {
            collisionCounter++;
            dynamicVtxCopy->z = dynamicVtx->z = (GBT_ROOM_5_MIN_Z - self->actor.world.pos.z) / self->actor.scale.z;
        }

        if (dynamicVtx->y != -BIGSLIME_RADIUS_F) {
            dynamicVtx->y += collisionCounter * 100.0f;
            dynamicVtxCopy->y = dynamicVtx->y;
        }
    }
}

void EnBigslime_DamageGekko(EnBigslime* self, PlayState* play) {
    s32 damageSpinTimer;

    self->damageSpinTimer--;
    damageSpinTimer = CLAMP_MAX(self->damageSpinTimer, 15);
    self->gekkoRot.y += 0x300 * damageSpinTimer;
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (self->damageSpinTimer == 0) {
        FUN_004ae710(self);
    }
}

static void EnBigslime_GekkoSfxOutsideBigslime(EnBigslime* self, u32 sfxId) {
    Audio_PlaySfx_AtPos(&self->gekkoProjectedPos, sfxId);
}

void EnBigslime_ThrowMinislime(EnBigslime* self, PlayState* play) {
    s16 jumpTimerStored;

    Math_ScaledStepToS(&self->gekkoRot.y, self->actor.yawTowardsPlayer, 0x300);
    if (FUN_004cfac0(&self->skelAnime, 40.5f, 2.0f / 3.0f) &&
        (self->minislimeToThrow->actor.params == MINISLIME_SETUP_GEKKO_THROW)) {
        EnBigslime_GekkoSfxOutsideBigslime(self, NA_SE_EN_FROG_THROW_SLIME);
        self->minislimeToThrow->actor.params = MINISLIME_GEKKO_THROW;
    }
    if (self->isAnimFinished) {
        jumpTimerStored = self->jumpTimer; // Stores jumpTimer so it doesn't get overwritten back to 150
        FUN_0037ca7c(self);
        self->jumpTimer = jumpTimerStored;
    }
}

void EnBigslime_FrozenFall(EnBigslime* self, PlayState* play) {
    s32 i;

    for (i = 0; i < BIGSLIME_NUM_RING_FACES; i++) {
        if (self->bigslimeCollider[i].base.atFlags & AT_HIT) {
            break;
        }
    }

    if (i != BIGSLIME_NUM_RING_FACES) {
        func_800B8D50(play, &self->actor, 7.0f, self->actor.yawTowardsPlayer, 5.0f, 0x10);
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        FUN_0040d554(self, play);
    }
}

#ifdef NON_MATCHING
// The intro's jump: MM3D also waits for the camera's step 14 (0x2806B8). 7 words off: the game sets the 0 of
// skelAnime.unk_89 again in each branch (0x2806A0, 0x280704).
static void EnBigslime_SetupCutsceneNoticePlayer(EnBigslime* self) {
    FUN_00512ba4(&self->skelAnime, 24);
    self->skelAnime.unk_89 = 0;
    self->noticeTimer = 38;
    self->actionFunc = FUN_00280734;
}

void EnBigslime_CutsceneStartBattle(EnBigslime* self, PlayState* play) {
    FUN_0033bdf8(self, play);
    if (self->isAnimFinished) {
        EnBigslime_SetupCutsceneNoticePlayer(self);
    } else if (!self->isInitJump && Math_ScaledStepToS(&self->gekkoRot.y, self->actor.yawTowardsPlayer, 0x200) &&
               (self->unk_3F28 == 14)) {
        FUN_0050f550(&self->skelAnime, (AnimationHeader*)4);
        self->skelAnime.unk_89 = 0;
        EnBigslime_GekkoSfxOutsideBigslime(self, NA_SE_EN_FROG_JUMP);
        self->isInitJump = true;
    }
}
#endif
}
