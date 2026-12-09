/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jso/z_en_jso.c: EnJso_Reappear, which
 * calls EnJso_SetupCirclePlayer (z_en_jso.cpp) out of line, where armcc would inline it in one unit. Body as mm's but
 * for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: a defeated Garo freezes the player for 5 frames
 * (mm's 3), the dust spawns when gameplayFrames % 12 is 0 (mm's % 8) and the current frame is read with
 * FUN_004ab850. EnJso_SetupFallDownAndTalk is static: MM3D inlines it (z_en_jso.cpp has its own for EnJso_Dead).
 * EnJso_Cower, as mm's; it calls EnJso_SetupJumpBack out of line. EnJso_DashAttack (NON_MATCHING) as mm's with
 * EnJso_SetupSlash and EnJso_SetupKnockedBack inlined, mm's AudioSfx_SetChannelIO as FUN_001aed18 on world.pos, and
 * Matrix_RotateY/Matrix_MultVec3f as FUN_00226120/FUN_00224540 on a local MtxF; EnJso_SetupKnockedBack clears speed
 * right after the animation and waits 45 frames (mm's 30). */
#include "game/actors/En_Jso/z_en_jso.h"

extern "C" {

static void EnJso_SetupFallDownAndTalk(EnJso* self, PlayState* play) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_FALL_DOWN);
    self->textIndex = 2;
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
    Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_NPC);
    self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
    self->actor.flags &= ~ACTOR_FLAG_FREEZE_EXCEPTION;
    self->action = EN_JSO_ACTION_FALL_DOWN_AND_TALK;
    self->actionFunc = EnJso_FallDownAndTalk;
}

void EnJso_Reappear(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    if (self->actor.colChkInfo.health <= 0) {
        Player* player = GET_PLAYER(play);

        player->actor.freezeTimer = 5;
    }

    Math_ApproachF(&self->actor.shape.shadowScale, 16.0f, 0.4f, 4.0f);
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xBB8, 0x14);

    if ((play->gameplayFrames % 12) == 0) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 8.0f,
                                 500, 10, true);
    }

    if (curFrame >= self->animEndFrame) {
        self->actor.gravity = -3.0f;
        if (self->actor.colChkInfo.health > 0) {
            self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
            EnJso_SetupCirclePlayer(self, play);
        } else {
            EnJso_SetupFallDownAndTalk(self, play);
        }
    }
}

void EnJso_Cower(EnJso* self, PlayState* play) {
    if (self->timer == 0) {
        EnJso_SetupJumpBack(self);
    }
}

#ifdef NON_MATCHING
// 2 words off: the game sets up the FUN_00224540 call's mtx argument (r1) before its src (r2), armcc the other way
// round (as in EnJso_Slash). Here, not in z_en_jso.cpp, where its definition stops armcc inlining
// EnJso_SetupDashAttack in EnJso_SpinBeforeAttack.

static void EnJso_SetupKnockedBack(EnJso* self) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_KNOCKED_BACK);
    self->actor.speed = 0.0f;
    self->bodyCollider.base.acFlags &= ~AC_HARD;
    self->timer = 45;
    self->action = EN_JSO_ACTION_KNOCKED_BACK;
    self->actionFunc = EnJso_KnockedBack;
}

static void EnJso_SetupSlash(EnJso* self, PlayState* play) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_SLASH_START);
    self->action = EN_JSO_ACTION_SLASH;
    Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 8.0f, 500,
                             10, true);
    Math_ApproachZeroF(&self->actor.speed, 0.3f, 3.0f);
    self->slashHitSomething = false;
    Actor_PlaySfx(&self->actor, NA_SE_IT_SWORD_SWING_HARD);
    self->actionFunc = EnJso_Slash;
}

void EnJso_DashAttack(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);
    s16 yawDiff;
    s16 absYawDiff;

    if ((self->rightSwordCollider.base.atFlags & AT_BOUNCED) || (self->leftSwordCollider.base.atFlags & AT_BOUNCED)) {
        self->rightSwordCollider.base.atFlags &= ~(AT_HIT | AT_BOUNCED);
        self->leftSwordCollider.base.atFlags &= ~(AT_HIT | AT_BOUNCED);
        if (self->swordState == EN_JSO_SWORD_STATE_BOTH_DRAWN) {
            MtxF mtx;
            Vec3f knockbackVelocity;

            FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(self->actor.yawTowardsPlayer));
            knockbackVelocity.x = 0.0f;
            knockbackVelocity.y = 0.0f;
            knockbackVelocity.z = -10.0f;
            FUN_00224540(&self->knockbackVelocity, &mtx, &knockbackVelocity);
            self->swordState = EN_JSO_SWORD_STATE_KNOCKED_OUT_OF_HANDS;
            self->attackMovementTimer = 0;
            self->disableBlure = true;
            FUN_001aed18(&self->actor.world.pos, NA_SE_EN_ANSATSUSYA_DASH_2, 1);
            EnJso_SetupKnockedBack(self);
            return;
        }
    }

    if ((self->actor.velocity.y < 0.0f) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->actor.velocity.y = 13.0f;
    }

    if (curFrame < self->animEndFrame) {
        return;
    }

    yawDiff = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;
    absYawDiff = ABS_ALT(yawDiff);

    if ((self->attackMovementTimer == 0) || (self->actor.xzDistToPlayer < 100.0f) || (absYawDiff > 0x4300)) {
        FUN_001aed18(&self->actor.world.pos, NA_SE_EN_ANSATSUSYA_DASH_2, 1);
        Math_ApproachZeroF(&self->actor.speed, 0.3f, 3.0f);
        EnJso_SetupSlash(self, play);
    }
}
#endif
}
