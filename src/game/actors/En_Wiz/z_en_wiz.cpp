/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wiz/z_en_wiz.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and in EnWiz_Dance MM3D's: the
 * end-of-animation check is FUN_0022dc60(skel, animEndFrame, 2/3), and mm's two `>= 3` tests are written `> 2`.
 * EnWiz_SetupWindUp is static (MM3D inlines it). EnWiz_Destroy: MM3D also frees its skeleton, the ten ghosts' skeletons
 * and models (0x32B358 to 0x32B38C) and two more models. */
#include "game/actors/En_Wiz/z_en_wiz.h"

extern "C" {

void EnWiz_Disappear(EnWiz* self, PlayState* play) {
    s32 i;

    Math_SmoothStepToS(&self->angularVelocity, 0, 0xA, 0xBB8, 0x14);
    self->actor.world.rot.y += self->angularVelocity;
    if ((self->fightState == EN_WIZ_FIGHT_STATE_FIRST_PHASE) || (self->action == EN_WIZ_ACTION_DAMAGED)) {
        Math_ApproachZeroF(&self->scale, 0.3f, 0.01f);
        Math_SmoothStepToS(&self->platformLightAlpha, self->targetPlatformLightAlpha, 5, 50, 0);
    } else {
        Math_ApproachZeroF(&self->scale, 0.3f, 0.001f);
        Math_SmoothStepToS(&self->platformLightAlpha, self->targetPlatformLightAlpha, 10, 50, 0);
        for (i = 0; i < self->platformCount; i++) {
            self->ghostRot[i].y += self->angularVelocity;
        }
    }

    Math_Vec3f_Copy(&self->staffTargetFlameScale, &gZeroVec3f);
    if (self->scale < 0.001f) {
        self->scale = 0.0f;

        if ((self->introCutsceneState == EN_WIZ_INTRO_CS_DISAPPEAR) && (self->introCutsceneTimer == 0)) {
            self->introCutsceneState = EN_WIZ_INTRO_CS_END;
            CutsceneManager_Stop(self->actor.csId);
            self->actor.flags &= ~ACTOR_FLAG_FREEZE_EXCEPTION;
        }

        if (self->introCutsceneState != EN_WIZ_INTRO_CS_DISAPPEAR) {
            self->alpha = 0;
            if (self->fightState == EN_WIZ_FIGHT_STATE_FIRST_PHASE) {
                self->ghostColliders.elements[0].base.acDmgInfo.dmgFlags = 0x1000202;
            }

            self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            self->actionFunc = EnWiz_SetupAppear;
        }
    }
}

static void EnWiz_SetupWindUp(EnWiz* self) {
    EnWiz_ChangeAnim(self, EN_WIZ_ANIM_WIND_UP, false);
    self->animLoopCounter = 0;
    self->actionFunc = EnWiz_WindUp;
}

void EnWiz_Dance(EnWiz* self, PlayState* play) {
    s32 i;

    Math_SmoothStepToS(&self->alpha, 255, 1, 5, 0);
    Math_ApproachF(&self->scale, 0.015f, 0.05f, 0.001f);
    Actor_PlaySfx(&self->actor, NA_SE_EN_WIZ_RUN);
    self->actor.world.rot.y += self->angularVelocity;
    if (self->fightState > EN_WIZ_FIGHT_STATE_SECOND_PHASE_GHOSTS_COPY_WIZROBE) {
        EnWiz_MoveGhosts(self);
    } else {
        for (i = 0; i < self->platformCount; i++) {
            self->ghostRot[i].y += self->angularVelocity;
        }
    }

    Math_SmoothStepToS(&self->angularVelocity, 0x1388, 0x64, 0x3E8, 0x3E8);
    Math_SmoothStepToS(&self->platformLightAlpha, self->targetPlatformLightAlpha, 20, 50, 10);
    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        if (self->animLoopCounter < 10) {
            self->animLoopCounter++;
        }
    }

    if ((self->animLoopCounter > 2) && !self->hasActiveProjectile) {
        self->targetPlatformLightAlpha = 0;
        EnWiz_SetupWindUp(self);
    }
}

void EnWiz_SetupDisappear(EnWiz* self) {
    if (self->action != EN_WIZ_ACTION_DAMAGED) {
        self->angularVelocity = 0x2710;
        self->timer = 0;
        EnWiz_ChangeAnim(self, EN_WIZ_ANIM_IDLE, false);
        self->action = EN_WIZ_ACTION_DISAPPEAR;
    } else {
        self->angularVelocity = 0x2710;
        self->actor.world.rot.y += self->angularVelocity;
    }

    self->targetPlatformLightAlpha = 0;
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_WIZ_DISAPPEAR);
    Math_SmoothStepToS(&self->angularVelocity, 0x1388, 0x64, 0x3E8, 0x3E8);
    self->actor.world.rot.y += self->angularVelocity;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = EnWiz_Disappear;
}

#ifdef NON_MATCHING
// 23 words off: the same code, but armcc rotates r6-r8 (the sound count, &ghostPos[i] and the platform slot) and
// s1/s2 against the game's. MM3D compares the squared distance with 900 (mm: sqrtf with 30) and folds the decrement
// into the test.
void EnWiz_MoveGhosts(EnWiz* self) {
    s32 i;
    s32 ghostNextPlatformIndex;
    s32 playSfx = false;

    for (i = 0; i < self->platformCount; i++) {
        if (self->ghostPos[i].x != 0.0f && self->ghostPos[i].z != 0.0f) {
            f32 diffX;
            f32 diffZ;

            ghostNextPlatformIndex = self->ghostNextPlatformIndex[i];
            diffX = self->platforms[ghostNextPlatformIndex]->world.pos.x - self->ghostPos[i].x;
            diffZ = self->platforms[ghostNextPlatformIndex]->world.pos.z - self->ghostPos[i].z;
            playSfx++;

            if (SQ(diffX) + SQ(diffZ) < SQ(30.0f)) {
                if (--self->ghostNextPlatformIndex[i] < 0) {
                    self->ghostNextPlatformIndex[i] = self->platformCount - 1;
                }
            }

            ghostNextPlatformIndex = self->ghostNextPlatformIndex[i];
            Math_ApproachF(&self->ghostPos[i].x, self->platforms[ghostNextPlatformIndex]->world.pos.x, 0.3f, 30.0f);
            Math_ApproachF(&self->ghostPos[i].y, self->platforms[ghostNextPlatformIndex]->world.pos.y, 0.3f, 30.0f);
            Math_ApproachF(&self->ghostPos[i].z, self->platforms[ghostNextPlatformIndex]->world.pos.z, 0.3f, 30.0f);
            self->ghostRot[i].y =
                Math_Vec3f_Yaw(&self->ghostPos[i], &self->platforms[ghostNextPlatformIndex]->world.pos);
        }
    }

    if (playSfx) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_WIZ_RUN);
    }
}
#endif

void EnWiz_Destroy(Actor* thisx, PlayState* play) {
    EnWiz* self = (EnWiz*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    Collider_DestroyJntSph(play, &self->ghostColliders);
    if (self->type != EN_WIZ_TYPE_FIRE_NO_BGM) {
        Audio_RestorePrevBgm(play);
    }

    FUN_001fd148(&self->skelAnime);
    for (s32 i = 0; i < ARRAY_COUNT(self->ghostModels); i++) {
        FUN_001fd148(&self->ghostSkelAnime[i]);
        self->ghostModels[i]->~Unk1D7194();
        FUN_001dace8(D_0072F7F0, self->ghostModels[i]);
    }

    FUN_004d196c(thisx, &self->unk_1B28, NULL);
    FUN_004d196c(thisx, &self->unk_1B24, NULL);
}
}
