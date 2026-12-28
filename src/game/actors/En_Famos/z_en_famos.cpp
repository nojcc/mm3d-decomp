/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Famos/z_en_famos.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. EnFamos_DeathSlam is NON_MATCHING: it inlines the death explosion setup (timer 25, mm's 17;
 * color filter 160 for 6 frames, mm's 255 for 4), and armcc saves this in r4 at entry where the game
 * keeps it in r0 until the color-filter call.
 * FUN_0055d4f8 (0x55D4F8), written from the game's code: turns to the yaw at unk_500, speeds up while not flipped and
 * calls FUN_0030b8ec once down at its base height. */
#include "game/actors/En_Famos/z_en_famos.h"

extern "C" {

void EnFamos_DeathFade(EnFamos* self, PlayState* play) {
    Actor* enBom;

    if (self->debrisTimer == 0) {
        enBom = self->actor.child;
        if (enBom != NULL) {
            enBom->parent = NULL;
        }
        Actor_Kill(&self->actor);
    }
}

#ifdef NON_MATCHING
// armcc copies this into r4 at entry. The game keeps it in r0 until Actor_SetColorFilter.
void EnFamos_DeathSlam(EnFamos* self, PlayState* play) {
    if (self->stateTimer == 25) {
        self->collider2AtFlags &= ~AT_ON;
    }

    if (self->stateTimer == 0) {
        self->actor.world.rot.x = 0x4000;
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 6);
        self->stateTimer = 25;
        Math_Vec3f_Copy(&self->targetDest, &self->actor.world.pos);
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->actionFunc = EnFamos_DeathExplosion;
    } else {
        self->stateTimer--;
    }
}
#endif

static void EnFamos_SetupAttackRebound(EnFamos* self) {
    self->actor.world.rot.x = 0x4000;
    self->actionFunc = EnFamos_AttackRebound;
    self->actor.speed = 0.0f;
}

void EnFamos_FinishAttack(EnFamos* self, PlayState* play) {
    if (self->stateTimer == 0) {
        self->collider2AtFlags &= ~AT_ON;
    }

    self->stateTimer--;
    if (FUN_004cfab0(&self->skelAnime)) {
        EnFamos_SetupAttackRebound(self);
    }
}

void FUN_0055d4f8(EnFamos* self, PlayState* play) {
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->unk_500, 0x200);
    if (self->animatedMaterialIndex == FAMOS_ANIMATED_MAT_NORMAL) {
        Math_StepToF(&self->actor.speed, 10.0f, 0.3f);
    }
    if (self->actor.world.pos.y <= self->baseHeight) {
        FUN_0030b8ec(&self->actor);
    }
}
}
