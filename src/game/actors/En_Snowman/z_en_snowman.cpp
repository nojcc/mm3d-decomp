/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Snowman/z_en_snowman.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; the offset is multiplied by
 * the sine and cosine rather than they by it, and mm's sDust statics are sEnSnowmanDust here so that their names are
 * unique. MM3D's EnSnowman_ReadySnowball reads curFrame through FUN_004ab850 and checks frames with FUN_004cfab0 and
 * FUN_004cfac0(skel, frame, 2/3), and its EnSnowman_SetupThrowSnowball (static: MM3D inlines it) throws at frames 17
 * and 14.5 (mm's 21 and 16). EnSnowman_Melt fades both skeletons' models (FUN_001e4d54, FUN_005e7cdc) as the timer
 * runs down, its smoke steps are for 30 frames a second (from 57, 1/18 and 2/3 of mm's scale step), and scale.z copies
 * scale.x. EnSnowman_SetupCombine gives the combine 600 frames (mm's 400, scaled to 30 frames a second). */
#include "game/actors/En_Snowman/z_en_snowman.h"

extern "C" {

extern Vec3f sEnSnowmanDustVelocity;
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
