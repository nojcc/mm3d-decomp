/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dg/z_en_dg.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; EnDg_PlaySfxGrowl is static
 * because MM3D inlines it, and MM3D's Animation_OnFrame is FUN_0022dc60 with its 2/3 step. EnDg_RunAfterAttacking
 * resets attackTimer to 30, mm's 20 times 1.5 (20 to 30 frames a second). EnDg_StartTextBox (static, inlined into
 * EnDg_SetupTalk) tests index < ENDG_INDEX_RACETRACK_13 + 1 (mm: <= ENDG_INDEX_RACETRACK_13). */
#include "game/actors/En_Dg/z_en_dg.h"

extern "C" {

static void EnDg_PlaySfxGrowl(EnDg* self, f32 frame) {
    if (FUN_0022dc60(&self->skelAnime, frame, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_GROAN);
    }
}

static void EnDg_PlaySfxAngryBark(EnDg* self, f32 frame) {
    if (FUN_0022dc60(&self->skelAnime, frame, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_ANG_BARK);
    }
}

void EnDg_SlowlyBackUpBeforeAttacking(EnDg* self, PlayState* play) {
    if (self->actor.xzDistToPlayer > 72.0f) {
        EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_JUMP_ATTACK);
        self->actionFunc = EnDg_JumpAttack;
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 4, 0x3E8, 1);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->actor.shape.rot.y = self->actor.wallYaw;
        EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_JUMP_ATTACK);
        self->actionFunc = EnDg_JumpAttack;
    }

    self->actor.world.rot.y = self->actor.shape.rot.y;
    Math_ApproachF(&self->actor.speed, -1.0f, 0.2f, 1.0f);
    Actor_MoveWithGravity(&self->actor);
    EnDg_PlaySfxWalk(self);
    EnDg_PlaySfxGrowl(self, 4.0f);
}

void EnDg_BarkAtGoron(EnDg* self, PlayState* play) {
    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 4, 0xC00);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (self->actor.xzDistToPlayer < 250.0f) {
        EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_WALK_BACKWARDS);
        self->timer = 75;
        self->actionFunc = EnDg_BackAwayFromGoron;
    }

    EnDg_PlaySfxAngryBark(self, 13.0f);
    EnDg_PlaySfxAngryBark(self, 19.0f);
}

void EnDg_RunAfterAttacking(EnDg* self, PlayState* play) {
    self->dogFlags &= ~DOG_FLAG_BOUNCED;
    Math_ApproachF(&self->actor.speed, 3.5f, 0.1f, 0.5f);
    Actor_MoveWithGravity(&self->actor);
    if (DECR(self->attackTimer) == 0) {
        self->attackTimer = 30;
        self->actionFunc = EnDg_ApproachPlayerToAttack;
    }

    EnDg_PlaySfxWalk(self);
    EnDg_PlaySfxAngryBark(self, 3.0f);
}

void EnDg_SetupIdleMove(EnDg* self, PlayState* play) {
    if (!(self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
        if ((self->index == ENDG_INDEX_SWAMP_SPIDER_HOUSE) ||
            ((self->index == ENDG_INDEX_ROMANI_RANCH) && (play->sceneNum == SCENE_OMOYA))) {
            EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_WALK);
        } else if (self->index == ENDG_INDEX_ROMANI_RANCH) {
            EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_RUN);
        } else if (play->sceneNum == SCENE_CLOCKTOWER) {
            EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_RUN);
        } else if (sRacetrackDogInfo[self->index].textId & 0x11) {
            EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_WALK);
        } else {
            EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_RUN);
        }

        self->actionFunc = EnDg_IdleMove;
    }
}

static void EnDg_StartTextBox(EnDg* self, PlayState* play) {
    if (self->index == ENDG_INDEX_SWAMP_SPIDER_HOUSE) {
        if (CURRENT_DAY == 1) {
            // Stupid master...
            Message_StartTextbox(play, 0x91C, NULL);
        } else {
            // I miss the ranch...
            Message_StartTextbox(play, 0x91E, NULL);
        }
    } else if ((self->index >= ENDG_INDEX_RACETRACK_0) && (self->index < ENDG_INDEX_RACETRACK_13 + 1)) {
        Message_StartTextbox(play, sRacetrackDogInfo[self->index].textId, NULL);
    } else if (self->index == ENDG_INDEX_ROMANI_RANCH) {
        // I wonder if I can stop practicing...
        Message_StartTextbox(play, 0x353D, NULL);
    } else {
        // Where did that Deku Scrub go?
        Message_StartTextbox(play, 0x627, NULL);
    }
}

void EnDg_SetupTalk(EnDg* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        EnDg_StartTextBox(self, play);
        self->actionFunc = EnDg_Talk;
    } else {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}
}
