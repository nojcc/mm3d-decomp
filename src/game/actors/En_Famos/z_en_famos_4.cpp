/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Famos/z_en_famos.c. `this` is `self`, the
 * animations are numbers, and the flying sounds are the ids the game loads (0x5221E4, 0x5583A4).
 * EnFamos_SetupChase is static and inlined; it sets world.rot.y before hoverTimer (0x5221C4, 0x55832C), mm after it.
 * FUN_0048ff38 (0x48FF38) is mm's EnFamos_SetupAttackAim; FUN_0050f550 is Animation_PlayOnce.
 * EnFamos_AttackRebound (0x522094): MM3D rises at up to 10 (mm's 5), attacks again from 50 above its base height if the
 * player is within 180 (0x522124) and the floor allows it (0x5220F0 to 0x522198): it changes to animation 0 at its last
 * frame (FUN_0046bf8c, 0x52214C to 0x52218C), stops and calls FUN_003798e8. It chases from 100 above, with the height
 * first in the test (0x5221AC). mm chases from the base height, or at a ceiling, which the game doesn't test.
 * FUN_005582bc (0x5582BC) is where mm has EnFamos_Alert: the same flying sounds, and EnFamos_SetupChase at its end.
 * MM3D drops mm's countdown and sine bob: it speeds up to 10 (0x5582F8 to 0x558304) and chases once 100 above its base
 * height (0x558308 to 0x558338), without mm's reset of world.pos.y to baseHeight. Below that it attacks when the player
 * is within 180 (0x558350) and the floor allows it, as mm's EnFamos_Chase does within 30.
 * FUN_0056cba4 (0x56CBA4) is where mm has EnFamos_StillIdle (the init at 0x398238 sets it, 0x39844C), without the
 * bobbing or the calmPos copy. EnFamos_IsPlayerSeen (static, inlined) looks 240 farther than aggroDistance, from the
 * actor itself (0x56CBC4 to 0x56CBE0). EnFamos_SetupAlert (static, inlined) stops before it sets the timer (0x56CC10,
 * 0x56CC18), sets 12 (mm's 8), drops mm's isCalm and calmPos, pitches up (0x56CC1C), lets unk_4E4 go on (0x56CC28)
 * and goes to FUN_005582bc. */
#include "game/actors/En_Famos/z_en_famos.h"

extern "C" {

static void EnFamos_SetupChase(EnFamos* self) {
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->hoverTimer = 0;
    self->actionFunc = EnFamos_Chase;
}

void FUN_0048ff38(EnFamos* self) {
    FUN_0050f550(&self->skelAnime, 0);
    self->actor.speed = 0.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_AMOS_VOICE);
    self->actionFunc = EnFamos_AttackAim;
}

void EnFamos_AttackRebound(EnFamos* self, PlayState* play) {
    s32 surfaceType;

    Math_StepToF(&self->actor.speed, 10.0f, 0.3f);
    if (self->actor.speed > 1.0f) {
        if (ABS_ALT(self->flipRot) > 0x4000) {
            Actor_PlaySfx_Flagged(&self->actor, 0x10006FD);
        } else {
            Actor_PlaySfx_Flagged(&self->actor, 0x10006FC);
        }
    }

    if (self->actor.world.pos.y > self->baseHeight + 50.0f) {
        surfaceType = FUN_004de2c0(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId);
        if ((self->actor.xzDistToPlayer < 180.0f) && (self->actor.floorHeight > BGCHECK_Y_MIN) &&
            ((surfaceType != 12) && (surfaceType != 13))) {
            FUN_0046bf8c(&self->skelAnime, 0, 1.0f, FUN_00240c08(&self->skelAnime, 0),
                         FUN_00240c08(&self->skelAnime, 0), ANIMMODE_ONCE, -3.0f);
            self->actor.speed = 0.0f;
            FUN_003798e8(self);
        }
    }

    if (self->actor.world.pos.y > self->baseHeight + 100.0f) {
        self->actor.speed = 0.0f;
        EnFamos_SetupChase(self);
    }
}

void FUN_005582bc(EnFamos* self, PlayState* play) {
    s32 surfaceType;

    if (ABS_ALT(self->flipRot) > 0x4000) {
        Actor_PlaySfx_Flagged(&self->actor, 0x10006FD);
    } else {
        Actor_PlaySfx_Flagged(&self->actor, 0x10006FC);
    }

    Math_StepToF(&self->actor.speed, 10.0f, 0.3f);

    if (self->actor.world.pos.y > self->baseHeight + 100.0f) {
        EnFamos_SetupChase(self);
    } else {
        surfaceType = FUN_004de2c0(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId);
        if ((self->actor.xzDistToPlayer < 180.0f) && (self->actor.floorHeight > BGCHECK_Y_MIN) &&
            ((surfaceType != 12) && (surfaceType != 13))) {
            FUN_0048ff38(self);
        }
    }
}

static s32 EnFamos_IsPlayerSeen(EnFamos* self, PlayState* play) {
    if ((Player_GetMask(play) != PLAYER_MASK_STONE) &&
        (FUN_00503b04(&GET_PLAYER(play)->actor, &self->actor.world.pos) < self->aggroDistance + 240.0f) &&
        Actor_IsFacingPlayer(&self->actor, 0x5000)) {
        return true;
    } else {
        return false;
    }
}

static void EnFamos_SetupAlert(EnFamos* self) {
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.speed = 0.0f;
    self->stateTimer = 12;
    self->actor.world.rot.x = 0x4000;
    self->unk_4E4->Resume();
    self->actionFunc = FUN_005582bc;
}

void FUN_0056cba4(EnFamos* self, PlayState* play) {
    if (EnFamos_IsPlayerSeen(self, play)) {
        EnFamos_SetupAlert(self);
    }
}
}
