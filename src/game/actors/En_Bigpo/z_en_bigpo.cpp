/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's idleTimer of 23 where mm's is 15. EnBigpo_SetupFireRevealed, EnBigpo_UpdateSpin,
 * EnBigpo_SetupSpinDown, EnBigpo_SetupWarpOut (idleTimer 48 where mm's is 32, speed cleared first) and
 * EnBigpo_SetupDeath, EnBigpo_InitHiddenFire, EnBigpo_SetupRevealedFireIdle (idleTimer 15000 where mm's is 10000) and
 * EnBigpo_SetupSpawnCutscene are static here because MM3D inlines them; SkelAnime_Update is MM3D's inline copy. The
 * hidden and revealed fire functions keep mm's order: their action functions refer to each other in a cycle, and in
 * another order armcc calls EnBigpo_SetupFireRevealed from EnBigpo_WaitingForDampe instead of inlining it. */
#include "game/actors/En_Bigpo/z_en_bigpo.h"

extern "C" {

static void EnBigpo_SetupFireRevealed(EnBigpo* self);
static void EnBigpo_SetupRevealedFireIdle(EnBigpo* self);

void FUN_00380010(EnBigpo* self, PlayState* play) {
    EnBigpo_AdjustPoAlpha(self, -13);
    if (self->mainColor.a == 0) { // fully invisible
        Actor_Kill(&self->actor);
    }
}

static void EnBigpo_UpdateSpin(EnBigpo* self) {
    s16 oldYaw = self->actor.shape.rot.y;

    self->actor.shape.rot.y += self->angularVelocity;
    if ((oldYaw < 0) && (self->actor.shape.rot.y > 0)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_PO_ROLL); // spinning sfx during spin attack
    }
}

static void EnBigpo_SetupSpinDown(EnBigpo* self) {
    self->collider.base.atFlags &= ~AT_ON;
    self->actionFunc = EnBigpo_SpinningDown;
}

static void EnBigpo_SetupSpinAttack(EnBigpo* self) {
    // set flying direction at player (not spinning direction)
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->actionFunc = EnBigpo_SpinAttack;
}

// MM3D spins up by 0x155 a frame (mm's 0x200 at 20 fps) and makes the collider metal once the spin passes 0xD55,
// which mm does in EnBigpo_SetupSpinUp.
void EnBigpo_SpinningUp(EnBigpo* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    self->angularVelocity += 0x155;
    EnBigpo_UpdateSpin(self);
    if (self->angularVelocity >= 0xD55) {
        self->collider.base.colMaterial = COL_MATERIAL_METAL;
        self->collider.base.acFlags |= AC_HARD;
        self->collider.base.atFlags |= AT_ON;
    }
    if (self->angularVelocity >= 0x2800) {
        EnBigpo_SetupSpinAttack(self);
    }
}

void EnBigpo_SpinAttack(EnBigpo* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yawDiff;

    FUN_004cfab0(&self->skelAnime);
    Math_StepToF(&self->actor.speed, 10.0f, 1.0f);
    Math_SmoothStepToF(&self->actor.world.pos.y, player->actor.world.pos.y, 0.3f, 7.5f, 1.0f);
    EnBigpo_UpdateSpin(self);
    yawDiff = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
    // because acFlags AC_HARD and COL_MATERIAL_METAL, if we hit it means we contacted as attack
    if ((self->collider.base.atFlags & AT_HIT) ||
        ((ABS_ALT(yawDiff) > 0x4000) && (self->actor.xzDistToPlayer > 50.0f))) {
        // hit the player OR the poe has missed and flew past player
        EnBigpo_SetupSpinDown(self);
    }
}

void EnBigpo_SpinningDown(EnBigpo* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    Math_SmoothStepToF(&self->actor.world.pos.y, player->actor.world.pos.y + 100.0f, 0.3f, 5.0f, 1.0f);
    Math_StepToF(&self->actor.speed, 0.0f, 0.2f);
    if (Math_ScaledStepToS(&self->angularVelocity, 0, 0x200)) {
        // spin down complete, re-allow hittable
        self->collider.base.colMaterial = COL_MATERIAL_HIT3;
        self->collider.base.acFlags &= ~AC_HARD;
        self->collider.elem.acDmgInfo.dmgFlags |= 0x8000;
        EnBigpo_SetupIdleFlying(self);
    }
    EnBigpo_UpdateSpin(self);
}

static void EnBigpo_SetupWarpOut(EnBigpo* self) {
    self->actor.speed = 0.0f;
    self->collider.base.acFlags &= ~AC_ON;
    self->collider.base.ocFlags1 &= ~OC1_ON;
    self->angularVelocity = 0x2000;
    self->idleTimer = 48;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_PO_DISAPPEAR);
    self->actionFunc = EnBigpo_WarpingOut;
}

static void EnBigpo_SetupDeath(EnBigpo* self) {
    self->idleTimer = 0;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.hintId = TATL_HINT_ID_NONE;
    self->collider.base.ocFlags1 &= ~OC1_ON;
    self->actionFunc = EnBigpo_BurnAwayDeath;
}

void EnBigpo_CheckHealth(EnBigpo* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->actor.colChkInfo.health == 0) {
            EnBigpo_SetupDeath(self);
        } else {
            EnBigpo_SetupWarpOut(self);
        }
    }
}

static void EnBigpo_SetupSpawnCutscene(EnBigpo* self) {
    CutsceneManager_Queue(self->actor.csId, 1);
    self->actionFunc = EnBigpo_WaitCutsceneQueue;
}

void EnBigpo_FireCounting(EnBigpo* self, PlayState* play) {
    EnBigpo* firePo;
    s32 activatedFireCount = 0;

    for (firePo = (EnBigpo*)self->actor.child; firePo; firePo = (EnBigpo*)firePo->actor.child) {
        if ((firePo->actor.params == BIG_POE_TYPE_REVEALED_FIRE) && (firePo->actionFunc == EnBigpo_RevealedFireIdle)) {
            activatedFireCount++;
        }
    }

    if (activatedFireCount == 3) { // all fires found
        EnBigpo_SetupSpawnCutscene(self);
    }
}

static void EnBigpo_InitHiddenFire(EnBigpo* self) {
    self->actor.draw = NULL;
    self->actionFunc = EnBigpo_WaitingForDampe;
}

void EnBigpo_WaitingForDampe(EnBigpo* self, PlayState* play) {
    if (self->actor.params == BIG_POE_TYPE_REVEALED_FIRE) {
        EnBigpo_SetupFireRevealed(self);
    }
}

static void EnBigpo_SetupFireRevealed(EnBigpo* self) {
    self->actor.draw = EnBigpo_RevealedFire;
    self->idleTimer = 23;
    self->actionFunc = EnBigpo_RevealedFireGrowing;
}

void EnBigpo_RevealedFireGrowing(EnBigpo* self, PlayState* play) {
    if (Math_StepToF(&self->actor.scale.x, 0.01f, 0.0005f)) {
        self->idleTimer--;
        if (self->idleTimer == 0) {
            EnBigpo_SetupRevealedFireIdle(self);
        }
    }
    self->actor.scale.z = self->actor.scale.x;
    self->actor.scale.y = ((0.01f - self->actor.scale.x) * 0.5f) + 0.01f;
}

static void EnBigpo_SetupRevealedFireIdle(EnBigpo* self) {
    self->idleTimer = 15000; // 8 minutes until the fire leaves, mm's 10000 at 30 frames a second
    self->actionFunc = EnBigpo_RevealedFireIdle;
}

void EnBigpo_RevealedFireIdle(EnBigpo* self, PlayState* play) {
    if (self->idleTimer > 0) {
        if (self->idleTimer == 0) {
            //! @bug: unreachable code
            self->actor.params = BIG_POE_TYPE_UNK5;
        }
    } else {
        if (Math_StepToF(&self->actor.scale.x, 0.0f, 0.001f)) {
            self->actor.params = BIG_POE_TYPE_CHOSEN_FIRE;
            EnBigpo_InitHiddenFire(self);
        }
        self->actor.scale.z = self->actor.scale.x;
        self->actor.scale.y = ((0.01f - self->actor.scale.x) * 0.5f) + 0.01f;
    }
}
static void EnBigpo_SetupScoopSoulLeaving(EnBigpo* self) {
    self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED);
    self->actionFunc = EnBigpo_ScoopSoulFadingAway;
}

void EnBigpo_ScoopSoulIdle(EnBigpo* self, PlayState* play) {
    DECR(self->idleTimer);
    if (Actor_HasParent(&self->actor, play)) {
        Actor_Kill(&self->actor);
        return;
    }

    if (self->idleTimer == 0) {
        // took too long, soul is leaving
        Actor_PlaySfx(&self->actor, NA_SE_EN_PO_LAUGH);
        EnBigpo_SetupScoopSoulLeaving(self);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MAX, 35.0f, 60.0f);
        self->actor.world.pos.y = (Math_SinF(self->idleTimer * (M_PIf / 30)) * 5.0f) + self->savedHeight;
    }
}
}
