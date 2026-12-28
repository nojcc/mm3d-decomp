/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Firefly/z_en_firefly.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and these MM3D differences:
 * - EnFirefly_SetupFlyAway, static because MM3D inlines it: it flies away for 225 frames (mm's 150) and morphs to its
 *   first animation, which mm's does not. It and EnFirefly_SetupFlyIdle set the play speed through FUN_004f7144
 *   (a one-store setter the linker inlines) where mm stores it.
 * - EnFirefly_SetupFlyIdle: the timer from MM3D's frame-scaled Rand_S16Offset (FUN_001f7488); speed
 *   Rand_ZeroOne() + 1.0f (mm's Rand_ZeroOne() * 1.5f + 1.5f); the altitude comparison reversed
 *   (world.pos.y > maxAltitude); the yaw from FUN_004e81c4 (mm's Actor_WorldYawTowardPoint).
 * - EnFirefly_DiveAttack: speed steps to 4.0f * 2/3 (mm's 4.0f); no Animation_OnFrame stop while facing the player
 *   and no 1.5f play speed otherwise; the altitude comparison reversed; freezeTimer != 0 (mm's > 0); the pitch from
 *   FUN_004e81bc (mm's Actor_WorldPitchTowardPoint).
 * - EnFirefly_Stunned: colorFilterTimer 60 (mm's 40), drawDmgEffAlpha 3.0f (mm's 2.0f), and it morphs to the first
 *   animation (-2 frames) before EnFirefly_SetupFlyIdle, which MM3D inlines there.
 * - EnFirefly_DisturbDiveAttack (NON_MATCHING): dives until the timer drops below 65 (mm's 40); the pitch from
 *   FUN_004e81bc; it inlines EnFirefly_SetupFlyIdle.
 * - FUN_003f9f04, mm's EnFirefly_Destroy by the destroy slot of the actor's profile (0x675AB0): it also frees the
 *   skeleton (FUN_001fd148, 0x3F9F28).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Firefly/z_en_firefly.h"

extern "C" {

typedef enum {
    /* 0 */ KEESE_FIRE,
    /* 3 */ KEESE_NORMAL = 3,
    /* 4 */ KEESE_ICE
} KeeseCurrentType;

typedef enum {
    /* 0 */ KEESE_AURA_NONE,
    /* 1 */ KEESE_AURA_FIRE,
    /* 2 */ KEESE_AURA_ICE
} KeeseAuraType;

void FUN_003f9f04(Actor* thisx, PlayState* play) {
    EnFirefly* self = (EnFirefly*)thisx;

    Collider_DestroySphere(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

void EnFirefly_SetupFlyIdle(EnFirefly* self) {
    self->timer = FUN_001f7488(70, 100);
    self->actor.speed = Rand_ZeroOne() + 1.0f;
    Math_ScaledStepToS(&self->actor.shape.rot.y, FUN_004e81c4(&self->actor, &self->actor.home.pos), 0x300);
    self->pitchTarget = ((self->actor.world.pos.y > self->maxAltitude) ? 0xC00 : -0xC00) + 0x1554;
    FUN_004f7144(&self->skelAnime, 1.0f);
    self->actionFunc = EnFirefly_FlyIdle;
}

static void EnFirefly_SetupFlyAway(EnFirefly* self) {
    self->timer = 225;
    self->pitchTarget = 0x954;
    FUN_004f7144(&self->skelAnime, 1.0f);
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)0, -2.0f);
    self->actionFunc = EnFirefly_FlyAway;
}

void EnFirefly_DiveAttack(EnFirefly* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f preyPos;

    SkelAnime_Update(&self->skelAnime);

    if (self->timer != 0) {
        self->timer--;
    }

    Math_StepToF(&self->actor.speed, 4.0f * 2.0f / 3.0f, 0.5f);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.wallYaw, 2, 0xC00, 0x300);
        Math_ScaledStepToS(&self->actor.shape.rot.x, self->pitchTarget, 0x100);
    } else if (Actor_IsFacingPlayer(&self->actor, 0x2800)) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0xC00, 0x300);
        CopyF32(&preyPos.x, &player->actor.world.pos.x);
        preyPos.y = player->actor.world.pos.y + 20.0f;
        CopyF32(&preyPos.z, &player->actor.world.pos.z);
        Math_SmoothStepToS(&self->actor.shape.rot.x, FUN_004e81bc(&self->actor, &preyPos) + 0x1554, 2, 0x400, 0x100);
    } else {
        if (self->actor.xzDistToPlayer > 80.0f) {
            Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0xC00, 0x300);
        }

        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->pitchTarget = 0x954;
        }

        if ((self->actor.bgCheckFlags & BGCHECKFLAG_CEILING) || (self->actor.world.pos.y > self->maxAltitude)) {
            self->pitchTarget = 0x2154;
        } else {
            self->pitchTarget = 0x954;
        }

        Math_ScaledStepToS(&self->actor.shape.rot.x, self->pitchTarget, 0x100);
    }

    if ((self->timer == 0) || (Player_GetMask(play) == PLAYER_MASK_STONE) || (player->stateFlags2 & PLAYER_STATE2_80) ||
        (player->actor.freezeTimer != 0)) {
        EnFirefly_SetupFlyAway(self);
    }
}

#ifdef NON_MATCHING
// EnFirefly_DisturbDiveAttack: the game loads 20.0f into s0 and the player's y into s1 for preyPos.y; armcc swaps them.
void EnFirefly_DisturbDiveAttack(EnFirefly* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f preyPos;

    SkelAnime_Update(&self->skelAnime);

    if (self->timer != 0) {
        self->timer--;
    }
    if (self->timer < 65) {
        Math_ScaledStepToS(&self->actor.shape.rot.x, -0xAAC, 0x100);
    } else {
        CopyF32(&preyPos.x, &player->actor.world.pos.x);
        preyPos.y = player->actor.world.pos.y + 20.0f;
        CopyF32(&preyPos.z, &player->actor.world.pos.z);
        Math_ScaledStepToS(&self->actor.shape.rot.x, FUN_004e81bc(&self->actor, &preyPos) + 0x1554, 0x100);
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x300);
    }

    if (self->timer == 0) {
        EnFirefly_SetupFlyIdle(self);
    }
}

#endif

void EnFirefly_Rebound(EnFirefly* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x100);
    Math_StepToF(&self->actor.velocity.y, 0.0f, 0.4f);
    if (Math_StepToF(&self->actor.speed, 0.0f, 0.15f)) {
        if (self->timer != 0) {
            self->timer--;
        }

        if (self->timer == 0) {
            EnFirefly_SetupFlyAway(self);
        }
    }
}

void EnFirefly_Stunned(EnFirefly* self, PlayState* play) {
    Math_ScaledStepToS(&self->actor.shape.rot.x, 0x1554, 0x100);
    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->actor.floorHeight == BGCHECK_Y_MIN)) {
        if (self->timer != 0) {
            self->timer--;
        }

        if (self->timer == 0) {
            if (self->currentType == KEESE_FIRE) {
                self->auraType = KEESE_AURA_FIRE;
            } else if (self->currentType == KEESE_ICE) {
                self->auraType = KEESE_AURA_ICE;
            }

            Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)0, -2.0f);
            EnFirefly_SetupFlyIdle(self);
        }
    } else {
        self->actor.colorFilterTimer = 60;

        if (self->drawDmgEffAlpha > 0.0f) {
            self->drawDmgEffAlpha = 3.0f;
        }
    }
}
}
