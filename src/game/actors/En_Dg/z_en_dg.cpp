/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dg/z_en_dg.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; EnDg_PlaySfxGrowl is static
 * because MM3D inlines it, and MM3D's Animation_OnFrame is FUN_0022dc60 with its 2/3 step. EnDg_RunAfterAttacking
 * resets attackTimer to 30, mm's 20 times 1.5 (20 to 30 frames a second). EnDg_StartTextBox (static, inlined into
 * EnDg_SetupTalk) tests index < ENDG_INDEX_RACETRACK_13 + 1 (mm: <= ENDG_INDEX_RACETRACK_13). EnDg_ApproachPlayer
 * sets only gravity (mm also zeroes velocity.y) and inlines EnDg_PlaySfxBark (static). EnDg_TryPickUp (NON_MATCHING)
 * reads mm's file statics sIsAnyDogHeld and sSelectedRacetrackDogInfo from PlayState, copies the dog's info one field
 * at a time (the game reloads index for each), and sets MM3D's unk_7E4 when the dog is picked up.
 * FUN_002dba04 (mm's EnDg_Destroy) frees the skeleton after the collider (0x2DBA28). */
#include "game/actors/En_Dg/z_en_dg.h"

extern "C" {

static void EnDg_PlaySfxGrowl(EnDg* self, f32 frame) {
    if (FUN_0022dc60(&self->skelAnime, frame, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_GROAN);
    }
}

static void EnDg_PlaySfxBark(EnDg* self, f32 frame) {
    if (FUN_0022dc60(&self->skelAnime, frame, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_BARK);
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

void EnDg_RunAwayFromGoron(EnDg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yRotation;

    if (self->actor.xzDistToPlayer < 250.0f) {
        Math_ApproachS(&self->actor.shape.rot.y, -self->actor.yawTowardsPlayer, 4, 0xC00);

        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            yRotation = self->actor.wallYaw;
        } else {
            yRotation = 0;
        }

        Math_SmoothStepToS(&self->actor.world.rot.y, yRotation, 4, 0x3E8, 1);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        if (player->actor.speed != 0.0f) {
            Math_ApproachF(&self->actor.speed, player->actor.speed, 0.2f, 1.0f);
        } else {
            Math_ApproachF(&self->actor.speed, 3.5f, 0.2f, 1.0f);
        }
    } else {
        EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_BARK);
        self->actionFunc = EnDg_BarkAtGoron;
    }

    if (self->actor.speed > 7.0f) {
        self->actor.speed = 7.0f;
    }

    Actor_MoveWithGravity(&self->actor);
    EnDg_PlaySfxWalk(self);

    if (FUN_0022dc60(&self->skelAnime, 3.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_CRY);
    } else if (FUN_0022dc60(&self->skelAnime, 6.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_WALK);
    }
}

void EnDg_ApproachPlayer(EnDg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->actor.gravity = -3.0f;
    if ((self->actor.xzDistToPlayer < 60.0f) && (self->collider.base.ocFlags1 & OC1_HIT)) {
        self->actor.shape.rot.y += 0x71C;
    } else {
        Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 4, 0xC00);
    }

    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (self->actor.xzDistToPlayer < 40.0f) {
        EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_SIT_DOWN);
        self->actionFunc = EnDg_SitNextToPlayer;
    } else if (player->stateFlags3 & PLAYER_STATE3_20000000) {
        if ((self->actor.xzDistToPlayer > 40.0f) && (player->speedXZ == 0.0f)) {
            Math_ApproachF(&self->actor.speed, 1.5f, 0.2f, 1.0f);
        } else {
            Math_ApproachF(&self->actor.speed, player->actor.speed, 0.2f, 1.0f);
        }
    } else {
        Math_ApproachF(&self->actor.speed, 3.5f, 0.2f, 1.0f);
    }

    EnDg_CheckForBremenMaskMarch(self, play);
    Actor_MoveWithGravity(&self->actor);
    EnDg_PlaySfxWalk(self);

    // If we're in this function, the player is either marching with the Bremen Mask, or
    // they're a Zora. The below code will make the dog repeatedly bark in the latter case.
    if (!(self->dogFlags & DOG_FLAG_FOLLOWING_BREMEN_MASK)) {
        EnDg_PlaySfxBark(self, 3.0f);
    }
}

#ifdef NON_MATCHING
// 38 words off: the game reads play->sIsAnyDogHeld from play + 0xCD00 but stores it through a pool literal (0xCD85,
// [lit, play]), two words longer; armcc uses play + 0xC000 for both, and the registers differ from there.
void EnDg_TryPickUp(EnDg* self, PlayState* play) {
    if (play->sIsAnyDogHeld && !(self->dogFlags & DOG_FLAG_HELD)) {
        self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
        self->dogFlags |= DOG_FLAG_HELD;
    } else if (!play->sIsAnyDogHeld && (self->dogFlags & DOG_FLAG_HELD)) {
        self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
        self->dogFlags &= ~DOG_FLAG_HELD;
    }

    if (Actor_HasParent(&self->actor, play)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_BARK);
        self->grabState = DOG_GRAB_STATE_HELD;
        play->sSelectedRacetrackDogInfo.color = sRacetrackDogInfo[self->index].color;
        play->sSelectedRacetrackDogInfo.index = sRacetrackDogInfo[self->index].index;
        play->sSelectedRacetrackDogInfo.textId = sRacetrackDogInfo[self->index].textId;
        if (!play->sIsAnyDogHeld) {
            self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
            play->sIsAnyDogHeld = true;
            self->dogFlags |= DOG_FLAG_HELD;
        }

        EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_SIT_DOWN);
        self->unk_7E4 = true;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.speed = 0.0f;
        if (Player_GetMask(play) == PLAYER_MASK_TRUTH) {
            self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            Actor_OfferTalk(&self->actor, play, 100.0f);
            self->actionFunc = EnDg_SetupTalk;
        } else {
            self->actionFunc = EnDg_Held;
        }
    } else {
        Actor_OfferCarry(&self->actor, play);
    }
}
#endif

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

void FUN_002dba04(Actor* thisx, PlayState* play) {
    EnDg* self = (EnDg*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
