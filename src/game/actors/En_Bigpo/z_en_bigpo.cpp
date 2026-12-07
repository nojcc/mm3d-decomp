/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's idleTimer of 23 where mm's is 15. EnBigpo_SetupFireRevealed, EnBigpo_UpdateSpin,
 * EnBigpo_SetupSpinDown, EnBigpo_SetupWarpOut (idleTimer 48 where mm's is 32, speed cleared first) and
 * EnBigpo_SetupDeath are static here because MM3D inlines them; SkelAnime_Update is MM3D's inline copy. */
#include "game/actors/En_Bigpo/z_en_bigpo.h"

extern "C" {

void FUN_00380010(EnBigpo* self, PlayState* play) {
    EnBigpo_AdjustPoAlpha(self, -13);
    if (self->mainColor.a == 0) { // fully invisible
        Actor_Kill(&self->actor);
    }
}

static void EnBigpo_SetupFireRevealed(EnBigpo* self) {
    self->actor.draw = EnBigpo_RevealedFire;
    self->idleTimer = 23;
    self->actionFunc = EnBigpo_RevealedFireGrowing;
}

void EnBigpo_WaitingForDampe(EnBigpo* self, PlayState* play) {
    if (self->actor.params == BIG_POE_TYPE_REVEALED_FIRE) {
        EnBigpo_SetupFireRevealed(self);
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
}
