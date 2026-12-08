/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jso/z_en_jso.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnJso_SetupDashAttack
 * is static (MM3D inlines it), the spin steps rot.x by mm's 0x1770 times 2/3 and the dash lasts 60 frames, mm's 40 (30
 * frames a second). On landing MM3D does not zero speed and velocity.y
 * first, as mm does before the dash setup sets them.
 * sIsAttacking and sIsPlayerLockedOn are the file's .data, at 0x0067AEF8.
 * EnJso_SetupReappear copies home.pos.y to floorHeight with CopyF32, and EnJso_CirclePlayer copies world.pos.y to
 * targetPos.y with it.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnJso_SetupReappear clears gravity before it sets the action (mm sets the action first).
 * EnJso_CirclePlayer does not set velocity.y to 10.0f on frame 6, plays the crying sound when gameplayFrames % 3 is 0
 * (mm's % 2), clears speed before it sets the action and, through FUN_004cfab0 and FUN_004cfac0, steps the
 * skeleton at 30 frames a second; EnJso_SetupSpinBeforeAttack sets speed and velocity.y before world.rot.y (mm
 * sets them after).
 * EnJso_Slash spawns its dust when gameplayFrames % 12 is 0 (mm's % 8), rotates a local MtxF with FUN_00226120
 * and FUN_00224540 (MM3D's Matrix_RotateY and Matrix_MultVec3f on a matrix of the caller's) where mm uses the
 * matrix stack, and sets disableBlure before it clears speed; EnJso_SetupKnockedBack clears speed right after the
 * animation (mm clears it last) and waits 45 frames (mm's 30); EnJso_SetupWaitAfterSlash waits 30 or 60 frames
 * (mm's 20 and 40).
 * EnJso_SetupJumpBack sets speed and velocity.y before the timer (mm sets the timer first) and waits 45 frames
 * (mm's 30). EnJso_Stunned ends the frozen effect below an alpha of 90 (mm's 60). EnJso_JumpBack's
 * Rand_S16Offset is FUN_001f7488.
 * EnJso_SetupSpinBeforeAttack, EnJso_SetupKnockedBack, EnJso_SetupWaitAfterSlash and EnJso_SetupFallDownAndTalk
 * are static: MM3D inlines them (z_en_jso_2.cpp has its own EnJso_SetupFallDownAndTalk for EnJso_Reappear).
 */
#include "game/actors/En_Jso/z_en_jso.h"

extern "C" {

// Seemingly a duplicate of the isAttacking instance variable. Its purpose is unknown.
static s32 sIsAttacking = false;

// Seemingly a duplicate of the isPlayerLockedOn instance variable. Its purpose is unknown.
static s32 sIsPlayerLockedOn = false;

#ifdef NON_MATCHING
// 3 words off: the velocity.y > 0.0f test loads velocity.y into s0 and 0.0f into s1, the game the other way round;
// the store order in EnJso_SetupDashAttack is the game's.
static void EnJso_SetupDashAttack(EnJso* self) {
    self->action = EN_JSO_ACTION_DASH_ATTACK;
    self->actor.speed = 15.0f;
    self->attackMovementTimer = 60;
    self->actor.velocity.y = 13.0f;
    self->bodyCollider.base.colMaterial = COL_MATERIAL_HIT2;
    self->bodyCollider.base.acFlags &= ~AC_HARD;
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_ENTRY);
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_DASH_2);
    self->actionFunc = EnJso_DashAttack;
}

void EnJso_SpinBeforeAttack(EnJso* self, PlayState* play) {
    self->actor.world.rot.x += 0x1770 * 2 / 3;
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xFA0, 0x14);

    if (self->actor.velocity.y > 0.0f) {
        return;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.world.rot.x = 0;
        self->actor.world.rot.y = self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        EnJso_SetupDashAttack(self);
    }
}
#endif

void EnJso_SetupReappear(EnJso* self, PlayState* play) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_APPEAR);
    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;

    if (self->isPlayerLockedOn) {
        self->isPlayerLockedOn = false;
        sIsPlayerLockedOn = false;
    }

    if (self->isAttacking) {
        self->isAttacking = false;
        sIsAttacking = false;
    }

    if (self->swordState != EN_JSO_SWORD_STATE_BOTH_DRAWN) {
        self->swordState = EN_JSO_SWORD_STATE_BOTH_DRAWN;
    }

    self->actor.shape.rot.x = self->actor.world.rot.x = 0;
    self->actor.shape.rot.y = self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    CopyF32(&self->actor.floorHeight, &self->actor.home.pos.y);
    Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 8.0f, 500,
                             10, true);
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_ENTRY);
    self->afterimageCount = 0;
    self->actor.gravity = 0.0f;
    self->action = EN_JSO_ACTION_REAPPEAR;
    self->actionFunc = EnJso_Reappear;
}

void EnJso_SetupCirclePlayer(EnJso* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    EnJso_ChangeAnim(self, EN_JSO_ANIM_BOUNCE);
    self->circlingAngularVelocity = 0x258;
    self->action = EN_JSO_ACTION_CIRCLE_PLAYER;
    self->circlingAngle = player->actor.shape.rot.y;
    self->actionFunc = EnJso_CirclePlayer;
}

#ifdef NON_MATCHING
// 3 words off: the game loads 200.0f before it adds circlingAngularVelocity to circlingAngle, armcc after the
// Math_SinS call.
static void EnJso_SetupSpinBeforeAttack(EnJso* self) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_DASH_ATTACK);
    self->actor.speed = 10.0f;
    self->actor.velocity.y = 20.0f;
    self->actor.world.rot.y = -self->actor.yawTowardsPlayer;
    self->actionFunc = EnJso_SpinBeforeAttack;
}

void EnJso_CirclePlayer(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);
    Player* player = GET_PLAYER(play);
    Vec3f targetPos;
    s32 pad;

    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_MOVING);

    if ((self->action != EN_JSO_ACTION_REAPPEAR) && (self->action != EN_JSO_ACTION_INTRO_CUTSCENE) &&
        (fabsf(player->actor.world.pos.y - self->actor.world.pos.y) > 60.0f)) {
        EnJso_SetupReappear(self, play);
        return;
    }

    if (curFrame < self->animEndFrame) {
        FUN_004cfab0(&self->skelAnime);
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        FUN_004cfab0(&self->skelAnime);
    }

    if (FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3)) {
        if ((play->gameplayFrames % 3) == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_CRYING);
        }
    }

    if (FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_SKIP);
        self->actor.speed = 0.0f;
        if (Rand_ZeroFloat(1.0f) < 0.5f) {
            self->circlingAngularVelocity = -self->circlingAngularVelocity;
        }
    }

    if ((self->attackTimer == 0) && !sIsAttacking && (!sIsPlayerLockedOn || self->isPlayerLockedOn)) {
        sIsAttacking = true;
        self->isAttacking = true;
        self->actor.speed = 0.0f;
        self->action = EN_JSO_ACTION_SPIN_BEFORE_ATTACK;
        EnJso_SetupSpinBeforeAttack(self);
        return;
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xFA0, 0x14);
    Math_ApproachF(&self->actor.speed, 5.0f, 0.3f, 2.0f);
    self->circlingAngle += self->circlingAngularVelocity;
    targetPos.x = (Math_SinS(self->circlingAngle) * 200.0f) + player->actor.world.pos.x;
    CopyF32(&targetPos.y, &self->actor.world.pos.y);
    targetPos.z = (Math_CosS(self->circlingAngle) * 200.0f) + player->actor.world.pos.z;
    Math_SmoothStepToS(&self->actor.world.rot.y, Math_Vec3f_Yaw(&self->actor.world.pos, &targetPos), 0xA, 0xFA0, 0x14);
}
#endif

#ifdef NON_MATCHING
// 2 words off: the game sets up the FUN_00224540 call's mtx argument before its src, armcc the other way round.
static void EnJso_SetupKnockedBack(EnJso* self) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_KNOCKED_BACK);
    self->actor.speed = 0.0f;
    self->bodyCollider.base.acFlags &= ~AC_HARD;
    self->timer = 45;
    self->action = EN_JSO_ACTION_KNOCKED_BACK;
    self->actionFunc = EnJso_KnockedBack;
}

static void EnJso_SetupWaitAfterSlash(EnJso* self) {
    if (self->slashHitSomething) {
        EnJso_ChangeAnim(self, EN_JSO_ANIM_SLASH_LOOP);
        self->timer = 30;
    } else {
        EnJso_ChangeAnim(self, EN_JSO_ANIM_SLASH_LOOP);
        self->timer = 60;
    }

    self->action = EN_JSO_ACTION_WAIT_AFTER_SLASH;
    self->actionFunc = EnJso_WaitAfterSlash;
}

void EnJso_Slash(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    Math_ApproachZeroF(&self->actor.speed, 0.5f, 5.0f);

    if ((play->gameplayFrames % 12) == 0) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 8.0f,
                                 500, 10, true);
    }

    if ((self->rightSwordCollider.base.atFlags & AT_HIT) || (self->leftSwordCollider.base.atFlags & AT_HIT)) {
        self->slashHitSomething = true;
        self->rightSwordCollider.base.atFlags &= ~AT_HIT;
        self->leftSwordCollider.base.atFlags &= ~AT_HIT;
    }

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
            self->disableBlure = true;
            EnJso_SetupKnockedBack(self);
            return;
        }
    }

    if (curFrame >= self->animEndFrame) {
        self->disableBlure = true;
        self->actor.speed = 0.0f;
        EnJso_SetupWaitAfterSlash(self);
    }
}
#endif

void EnJso_Stunned(EnJso* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) {
        if ((self->drawDmgEffAlpha != 0) && (self->drawDmgEffAlpha < 90)) {
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
        }
    }

    if ((self->timer == 0) && (self->drawDmgEffAlpha == 0)) {
        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
            (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_JSO_BODYPART_MAX, 2, 0.3f, 0.2f);
            self->drawDmgEffAlpha = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        }

        EnJso_SetupJumpBack(self);
    }
}

void EnJso_SetupJumpBack(EnJso* self) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_JUMP_BACK);
    self->action = EN_JSO_ACTION_JUMP_BACK;
    self->actor.speed = 7.0f;
    self->actor.velocity.y = 20.0f;
    self->timer = 45;

    if (self->swordState != EN_JSO_SWORD_STATE_BOTH_DRAWN) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_SWORD);
        self->swordState = EN_JSO_SWORD_STATE_BOTH_DRAWN;
    }

    self->actor.world.rot.y += 0x8000;
    self->actionFunc = EnJso_JumpBack;
}

void EnJso_JumpBack(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xBB8, 0x14);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.speed = 0.0f;
    }

    if ((self->timer == 0) || ((curFrame >= self->animEndFrame) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND))) {
        self->actor.world.rot.x = 0;
        self->actor.velocity.y = 0.0f;
        self->actor.speed = 0.0f;
        self->timer = 0;
        sIsAttacking = false;
        self->isAttacking = false;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->attackTimer = FUN_001f7488(10, 10);
        EnJso_SetupCirclePlayer(self, play);
    }
}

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

void EnJso_Dead(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
        (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
        if (self->drawDmgEffAlpha != 0) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_JSO_BODYPART_MAX, 2, 0.3f, 0.2f);
            self->drawDmgEffAlpha = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        } else {
            return;
        }
    }

    if ((curFrame >= self->animEndFrame) && (self->timer == 0)) {
        EnJso_SetupFallDownAndTalk(self, play);
    }
}
}
