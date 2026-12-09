/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Snowman/z_en_snowman.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; the offset is multiplied by
 * the sine and cosine rather than they by it, and mm's sDust statics are sEnSnowmanDust here so that their names are
 * unique. MM3D's EnSnowman_ReadySnowball reads curFrame through FUN_004ab850 and checks frames with FUN_004cfab0 and
 * FUN_004cfac0(skel, frame, 2/3), and its EnSnowman_SetupThrowSnowball (static: MM3D inlines it) throws at frames 17
 * and 14.5 (mm's 21 and 16). EnSnowman_Melt fades both skeletons' models (FUN_001e4d54, FUN_005e7cdc) as the timer
 * runs down, its smoke steps are for 30 frames a second (from 57, 1/18 and 2/3 of mm's scale step), and scale.z copies
 * scale.x. EnSnowman_SetupCombine gives the combine 600 frames (mm's 400, scaled to 30 frames a second).
 * sEnSnowmanDustVelocity is built by a constructor at start-up (Vec3fCtor; the file's static constructor,
 * docs/compiler.md). CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING
 * section 6). EnSnowman_SetupReadySnowball, EnSnowman_SetupSubmerge, EnSnowman_Emerge, EnSnowman_Idle,
 * EnSnowman_Submerge and EnSnowman_Damaged update the skeleton with FUN_004cfab0 and take Animation_GetLastFrame as
 * FUN_00240c08(skel, index), and EnSnowman_SetupSubmerge's Animation_Change is FUN_0048e844 (the animation by handle).
 * EnSnowman_SetupReadySnowball and EnSnowman_SetupSubmerge are defined before their callers: MM3D inlines them in
 * EnSnowman_Emerge, EnSnowman_Idle and EnSnowman_Damaged, and calls them out of line elsewhere. EnSnowman_SetupIdle and
 * EnSnowman_SetupDead are static: MM3D inlines them. EnSnowman_SetupIdle idles for 90 frames (mm's 60).
 * EnSnowman_Emerge: the Eeno throws 5 snowballs before idling (mm's 3), and in the idle branch scale.y is set before
 * AC_ON (mm sets AC_ON first).
 * EnSnowman_Damaged: the spin is CLAMP_MAX(timer, 15) * 0x200 (mm's 10 and 0x300, for 30 frames a second).
 */
#include "game/actors/En_Snowman/z_en_snowman.h"

extern "C" {

static Vec3fCtor sEnSnowmanDustVelocity(0.0f, 1.5f, 0.0f);
static Color_RGBA8 sEnSnowmanDustPrimColor = { 250, 250, 250, 255 };

static Color_RGBA8 sEnSnowmanDustEnvColor = { 180, 180, 180, 255 };

void EnSnowman_SpawnCircularDustEffect(EnSnowman* self, PlayState* play) {
    s16 angle = 0;
    Vec3f pos;
    f32 offset;
    s32 i;

    pos.y = (Rand_ZeroFloat(10.0f) * self->eenoScale) + self->actor.world.pos.y;
    for (i = 0; i < 16; i++) {
        offset = (Rand_ZeroFloat(10.0f) + 20.0f) * self->eenoScale;
        pos.x = (offset * Math_SinS(angle)) + self->actor.world.pos.x;
        pos.z = (offset * Math_CosS(angle)) + self->actor.world.pos.z;
        func_800B0DE0(play, &pos, &sEnSnowmanDustVelocity, &gZeroVec3f, &sEnSnowmanDustPrimColor,
                      &sEnSnowmanDustEnvColor, self->eenoScale * 400.0f, 10);
        angle += 0x1000;
    }
}

static void EnSnowman_SetupThrowSnowball(EnSnowman* self) {
    if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        Animation_PlayOnce(&self->skelAnime, &gEenoLargeSnowballThrowAnim);
        self->fwork.frameToThrowSnowball = 17.0f;
    } else {
        Animation_PlayOnce(&self->skelAnime, &gEenoThrowAnim);
        self->fwork.frameToThrowSnowball = 14.5f;
    }
    self->work.snowballsToThrowBeforeIdling--;
    self->actionFunc = EnSnowman_ThrowSnowball;
}

#ifdef NON_MATCHING
// 10 words off: the game branches from the wall-yaw and Rand_Next arms of the last else-if chain to one shared store
// and return; armcc copies the return into each arm. Its calls keep EnSnowman_SetupCombine out of line in
// EnSnowman_Submerge, as in the game.
static void EnSnowman_SetupEmerge(EnSnowman* self, PlayState* play) {
    Animation_PlayOnce(&self->skelAnime, &gEenoEmergeAnim);
    Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_SURFACE);
    self->collider.dim.radius = (s16)(self->eenoScale * 40.0f);
    self->collider.dim.height = (s16)(self->eenoScale * 25.0f);
    self->actor.draw = EnSnowman_Draw;
    self->actor.scale.y = self->actor.scale.x * 0.4f;
    self->actor.speed = 0.0f;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    EnSnowman_SpawnCircularDustEffect(self, play);
    self->collider.base.acFlags &= ~AC_ON;
    self->actionFunc = EnSnowman_Emerge;
}

void EnSnowman_MoveSnowPile(EnSnowman* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f combinePos;

    FUN_004cfab0(&self->snowPileSkelAnime);
    if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_YMAJIN_MOVE);
    } else {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_YMAJIN_MINI_MOVE);
    }

    if (self->work.timer > 0) {
        self->work.timer--;
    }

    if (self->work.timer == 0) {
        self->collider.base.acFlags |= AC_ON;
    }

    if ((self->combineTimer == 0) && (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_SPLIT)) {
        // Sets the combinePos to be the average position of all living split Eenos.
        if ((self->actor.parent->colChkInfo.health != 0) && (self->actor.child->colChkInfo.health != 0)) {
            combinePos.x =
                (self->actor.parent->world.pos.x + self->actor.child->world.pos.x + self->actor.world.pos.x) *
                (1.0f / 3.0f);
            combinePos.z =
                (self->actor.parent->world.pos.z + self->actor.child->world.pos.z + self->actor.world.pos.z) *
                (1.0f / 3.0f);
        } else if (self->actor.parent->colChkInfo.health != 0) {
            combinePos.x = (self->actor.parent->world.pos.x + self->actor.world.pos.x) / 2.0f;
            combinePos.z = (self->actor.parent->world.pos.z + self->actor.world.pos.z) / 2.0f;
        } else if (self->actor.child->colChkInfo.health != 0) {
            combinePos.x = (self->actor.child->world.pos.x + self->actor.world.pos.x) / 2.0f;
            combinePos.z = (self->actor.child->world.pos.z + self->actor.world.pos.z) / 2.0f;
        } else {
            CopyF32(&combinePos.x, &self->actor.world.pos.x);
            CopyF32(&combinePos.z, &self->actor.world.pos.z);
        }

        CopyF32(&combinePos.y, &self->actor.world.pos.y);
        EnSnowman_SetupCombine((EnSnowman*)self->actor.parent, play, &combinePos);
        EnSnowman_SetupCombine((EnSnowman*)self->actor.child, play, &combinePos);
        EnSnowman_SetupCombine(self, play, &combinePos);
    } else if ((self->work.timer == 0) && (fabsf(self->actor.playerHeightRel) < 60.0f) &&
               (self->actor.xzDistToPlayer < self->attackRange) && (Player_GetMask(play) != PLAYER_MASK_STONE) &&
               !(player->stateFlags1 & PLAYER_STATE1_800000)) {
        EnSnowman_SetupEmerge(self, play);
    } else if (self->snowPileTargetRotY != self->actor.shape.rot.y) {
        if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->snowPileTargetRotY, 0x100)) {
            self->turningOnSteepSlope = false;
        }

        self->actor.world.rot.y = self->actor.shape.rot.y;
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->snowPileTargetRotY = self->actor.wallYaw;
    } else if (FUN_00503b04(&self->actor, &self->actor.home.pos) > 200.0f) {
        self->snowPileTargetRotY = FUN_004e81c4(&self->actor, &self->actor.home.pos) + ((s32)Rand_Next() >> 0x14);
    } else if (Rand_ZeroOne() < 0.02f) {
        self->snowPileTargetRotY += (s16)(((Rand_Next() >> 0x13) + 0x1000) * ((Rand_ZeroOne() < 0.5f) ? -1 : 1));
    }
}
#endif

void EnSnowman_SetupReadySnowball(EnSnowman* self) {
    CopyF32(&self->actor.scale.y, &self->actor.scale.x);
    if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        self->fwork.frameToStartHoldingSnowball = 15.0f;
        Animation_PlayOnce(&self->skelAnime, &gEenoLargeSnowballCreateAnim);
    } else {
        self->fwork.frameToStartHoldingSnowball = 6.0f;
        Animation_PlayOnce(&self->skelAnime, &gEenoSmallSnowballCreateAnim);
    }

    self->actionFunc = EnSnowman_ReadySnowball;
}

static void EnSnowman_SetupIdle(EnSnowman* self) {
    Animation_PlayLoop(&self->skelAnime, &gEenoIdleAnim);
    self->work.timer = 90;
    self->actionFunc = EnSnowman_Idle;
}

void EnSnowman_SetupSubmerge(EnSnowman* self, PlayState* play) {
    FUN_0048e844(&self->skelAnime, &gEenoEmergeAnim, -1.0f, FUN_00240c08(&self->skelAnime, EENO_ANIM_EMERGE), 0.0f,
                 ANIMMODE_ONCE, -3.0f);
    EnSnowman_SpawnCircularDustEffect(self, play);
    Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_HIDE);
    self->actionFunc = EnSnowman_Submerge;
}

void EnSnowman_Emerge(EnSnowman* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    Math_StepToF(&self->actor.scale.y, self->actor.scale.x,
                 (self->actor.scale.x * 0.6f) / FUN_00240c08(&self->skelAnime, EENO_ANIM_EMERGE));
    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x1000);

    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->combineState == EN_SNOWMAN_COMBINE_STATE_ACTIVE) {
            EnSnowman_SetupSubmerge(self, play);
        } else if (!(player->stateFlags1 & PLAYER_STATE1_800000) && (Player_GetMask(play) != PLAYER_MASK_STONE)) {
            self->collider.base.acFlags |= AC_ON;
            self->work.snowballsToThrowBeforeIdling = 5;
            EnSnowman_SetupReadySnowball(self);
        } else {
            CopyF32(&self->actor.scale.y, &self->actor.scale.x);
            self->collider.base.acFlags |= AC_ON;
            EnSnowman_SetupIdle(self);
        }
    }
}

void EnSnowman_ReadySnowball(EnSnowman* self, PlayState* play) {
    Vec3f pos;

    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x1000);
    if ((EN_SNOWMAN_GET_TYPE(&self->actor) != EN_SNOWMAN_TYPE_LARGE) && self->isHoldingSnowball &&
        ((play->gameplayFrames % 2) != 0)) {
        pos.x = Rand_CenteredFloat(10.0f) + self->snowballPos.x;
        pos.y = Rand_CenteredFloat(10.0f) + self->snowballPos.y;
        pos.z = Rand_CenteredFloat(10.0f) + self->snowballPos.z;
        func_800B0DE0(play, &pos, &sEnSnowmanDustVelocity, &gZeroVec3f, &sEnSnowmanDustPrimColor,
                      &sEnSnowmanDustEnvColor, 500, 30);
    } else if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        if ((FUN_004ab850(&self->skelAnime) > 3.0f) && (FUN_004ab850(&self->skelAnime) < 14.0f) &&
            ((play->gameplayFrames % 2) != 0)) {
            pos.x =
                (self->actor.world.pos.x + (Math_SinS(self->actor.shape.rot.y) * 70.0f)) + Rand_CenteredFloat(40.0f);
            pos.y = self->actor.world.pos.y + Rand_CenteredFloat(20.0f);
            pos.z =
                (self->actor.world.pos.z + (Math_CosS(self->actor.shape.rot.y) * 70.0f)) + Rand_CenteredFloat(40.0f);
            func_800B0DE0(play, &pos, &sEnSnowmanDustVelocity, &gZeroVec3f, &sEnSnowmanDustPrimColor,
                          &sEnSnowmanDustEnvColor, 1000, 150);
        }
    }

    if (FUN_004cfab0(&self->skelAnime)) {
        EnSnowman_SetupThrowSnowball(self);
    } else if (FUN_004cfac0(&self->skelAnime, self->fwork.frameToStartHoldingSnowball, 2.0f / 3.0f)) {
        if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_HOLD_SNOW);
        } else {
            Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_MINI_HOLD);
        }

        self->isHoldingSnowball = true;
    }
}

void EnSnowman_Idle(EnSnowman* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (self->work.timer > 0) {
        self->work.timer--;
    } else {
        EnSnowman_SetupSubmerge(self, play);
    }
}

void EnSnowman_Submerge(EnSnowman* self, PlayState* play) {
    Math_StepToF(&self->actor.scale.y, self->actor.scale.x * 0.4f,
                 (self->actor.scale.x * 0.6f) / FUN_00240c08(&self->skelAnime, EENO_ANIM_EMERGE));

    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->combineState == EN_SNOWMAN_COMBINE_STATE_ACTIVE) {
            self->actor.draw = EnSnowman_DrawSnowPile;
            self->collider.base.acFlags |= AC_ON;

            // Calling EnSnowman_SetupCombine while EnSnowman_Submerge is our actionFunc will result
            // in the broken target scale bug described in EnSnowman_SetupCombine.
            EnSnowman_SetupCombine(self, play, &self->combinePos);
        } else {
            EnSnowman_SetupMoveSnowPile(self);
        }
    }
}

void EnSnowman_Melt(EnSnowman* self, PlayState* play) {
    Vec3f smokeVelocity;
    Vec3f smokePos;

    self->work.timer--;
    FUN_001e4d54(FUN_001f26c8(self->skelAnime.model), 4);
    FUN_005e7cdc(FUN_001f26c8(self->skelAnime.model), 4, 0.0f, 0.0f, 0.0f, self->work.timer * (1.0f / 75.0f));
    FUN_001e4d54(FUN_001f26c8(self->snowPileSkelAnime.model), 4);
    FUN_005e7cdc(FUN_001f26c8(self->snowPileSkelAnime.model), 4, 0.0f, 0.0f, 0.0f, self->work.timer * (1.0f / 75.0f));
    if ((self->work.timer >= 57) && !(self->work.timer & 1)) {
        smokeVelocity.y = (self->work.timer - 57) * (1.0f / 18.0f);
        smokeVelocity.x = Rand_CenteredFloat(1.5f) * smokeVelocity.y;
        smokeVelocity.z = Rand_CenteredFloat(1.5f) * smokeVelocity.y;
        smokeVelocity.y += 0.8f;
        smokePos.x = ((smokeVelocity.x >= 0.0f ? 1.0f : -1.0f) * Rand_ZeroFloat(20.0f) * self->eenoScale) +
                     self->actor.world.pos.x;
        smokePos.z = ((smokeVelocity.z >= 0.0f ? 1.0f : -1.0f) * Rand_ZeroFloat(20.0f) * self->eenoScale) +
                     self->actor.world.pos.z;
        smokePos.y = self->actor.world.pos.y + 3.0f;
        EffectSsIceSmoke_Spawn(play, &smokePos, &smokeVelocity, &gZeroVec3f, self->eenoScale * 300.0f);
    }

    if (self->work.timer == 0) {
        Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x60);
        if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_SPLIT) {
            EnSnowman_SetupSplitDoNothing(self);
        } else if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
            Actor_Kill(self->actor.parent);
            Actor_Kill(self->actor.child);
            Actor_Kill(&self->actor);
        } else {
            Actor_Kill(&self->actor);
        }
    }

    self->actor.scale.y = self->work.timer * (0.0002f * 2 / 3) * self->eenoScale;
    self->actor.scale.x = (self->eenoScale * (1.4f * 0.01f)) - (0.4f * self->actor.scale.y);
    self->actor.scale.z = self->actor.scale.x;
}

static void EnSnowman_SetupDead(EnSnowman* self) {
    self->drawDmgEffAlpha = 0.0f;
    self->actionFunc = EnSnowman_Dead;
}

void EnSnowman_Damaged(EnSnowman* self, PlayState* play) {
    s32 angularVelocityScale;

    FUN_004cfab0(&self->skelAnime);
    angularVelocityScale = CLAMP_MAX(self->work.timer, 15);
    self->actor.shape.rot.y += angularVelocityScale * 0x200;
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);

    if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        Math_StepToF(&self->actor.scale.y, 1.3f * 0.01f, 0.7f * 0.001f);
        CopyF32(&self->actor.scale.x, &self->actor.scale.y);
        CopyF32(&self->actor.scale.z, &self->actor.scale.y);
    }

    if (self->work.timer > 0) {
        self->work.timer--;
    } else if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_SPLIT);
        EnSnowman_SpawnCircularDustEffect(self, play);
        self->drawDmgEffAlpha = 0.0f;
        EnSnowman_CreateSplitEeno((EnSnowman*)self->actor.parent, &self->actor.world.pos,
                                  self->actor.shape.rot.y + 0x10000 / 3);
        EnSnowman_CreateSplitEeno((EnSnowman*)self->actor.child, &self->actor.world.pos,
                                  self->actor.shape.rot.y - 0x10000 / 3);
        EnSnowman_CreateSplitEeno(self, &self->actor.world.pos, self->actor.shape.rot.y);

        // This is a hack to reuse EnSnowman_SpawnBigSnowballFragmentEffects, since it
        // draws the fragments at snowballPos.
        Math_Vec3f_Copy(&self->snowballPos, &self->actor.world.pos);
        EnSnowman_SpawnBigSnowballFragmentEffects(self, play);
    } else if (self->actor.colChkInfo.health != 0) {
        self->collider.base.acFlags |= AC_ON;
        EnSnowman_SetupSubmerge(self, play);
    } else {
        EnSnowman_SetupDead(self);
    }
}

void EnSnowman_SetupCombine(EnSnowman* self, PlayState* play, Vec3f* combinePos) {
    if (self->actor.colChkInfo.health == 0) {
        self->combineState = 2;
    } else {
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        Math_Vec3f_Copy(&self->combinePos, combinePos);
        self->combineState = 1;

        if (self->actionFunc != EnSnowman_Submerge) {
            self->combineTimer = 600;
            self->fwork.targetScaleDuringCombine = 0.01f;
        }

        if (self->actor.draw == EnSnowman_DrawSnowPile) {
            self->actor.speed = 3.0f;
            self->actionFunc = EnSnowman_Combine;
        } else {
            self->isHoldingSnowball = false;
            self->actor.speed = 0.0f;
            EnSnowman_SetupSubmerge(self, play);
        }
    }
}
}
