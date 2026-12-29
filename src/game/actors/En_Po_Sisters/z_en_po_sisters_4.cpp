/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Sisters/z_en_po_sisters.c.
 * FUN_0053c7f8 is mm's EnPoSisters_AimlessIdleFlying, with EnPoSisters_SetupInvestigating and
 * EnPoSisters_SetupAimlessIdleFlying2 inlined. `this` is `self`. MM3D's: FUN_004cfab0 updates the skeleton and
 * FUN_004cfac0 tests its frame at 2/3 speed (0x53C830). */
#include "game/actors/En_Po_Sisters/z_en_po_sisters.h"

extern "C" {

#ifdef NON_MATCHING
// 1 word off: the game has the word 0xFFFFFFFF after the last constant (0x53C954), which nothing in it loads.
static void EnPoSisters_SetupInvestigating(EnPoSisters* self) {
    self->actionFunc = FUN_0024f320;
}

static void EnPoSisters_SetupAimlessIdleFlying2(EnPoSisters* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)6, -3.0f);
    self->idleFlyingAnimationCounter = FUN_001f7488(2, 3);
    self->actor.speed = 0.0f;
    self->actionFunc = EnPoSisters_AimlessIdleFlying2;
}

void FUN_0053c7f8(EnPoSisters* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_StepToF(&self->actor.speed, 1.0f, 0.2f);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3.0f)) {
        DECR(self->idleFlyingAnimationCounter);
    }

    if ((self->actor.xzDistToPlayer < 600.0f) && (fabsf(self->actor.playerHeightRel + 5.0f) < 30.0f)) {
        EnPoSisters_SetupInvestigating(self);
    } else if ((self->idleFlyingAnimationCounter == 0) && Math_StepToF(&self->actor.speed, 0.0f, 0.2f)) {
        EnPoSisters_SetupAimlessIdleFlying2(self);
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        Math_ScaledStepToS(&self->actor.world.rot.y, FUN_004e81c4(&self->actor, &self->actor.home.pos), 0x71C);
    } else if (FUN_00503b04(&self->actor, &self->actor.home.pos) > 600.0f) {
        Math_ScaledStepToS(&self->actor.world.rot.y, FUN_004e81c4(&self->actor, &self->actor.home.pos), 0x71C);
    }
}
#endif
}
