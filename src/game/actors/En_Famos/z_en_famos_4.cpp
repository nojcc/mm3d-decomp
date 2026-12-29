/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Famos/z_en_famos.c.
 * EnFamos_AttackRebound. `this` is `self`. MM3D's: it rises at up to 10 (mm's 5), attacks again from 50 above its base
 * height if the player is near and the floor allows it, and chases from 100 above; mm chases from the base height or at
 * a ceiling (the game tests no ceiling, 0x52219C to 0x5221B4). The sounds are the ids the game loads (0x5221E4,
 * 0x5221E8). */
#include "game/actors/En_Famos/z_en_famos.h"

extern "C" {

#ifdef NON_MATCHING
// 13 words off: the game loads the two sides of two compares the other way round (0x522128, 0x5221AC) and stores
// world.rot.y first (0x5221C4).
static void EnFamos_SetupChase(EnFamos* self) {
    self->hoverTimer = 0;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnFamos_Chase;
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

    if (self->baseHeight + 50.0f < self->actor.world.pos.y) {
        surfaceType = FUN_004de2c0(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId);
        if ((self->actor.xzDistToPlayer < 180.0f) && (self->actor.floorHeight > BGCHECK_Y_MIN) &&
            ((surfaceType != 12) && (surfaceType != 13))) {
            FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)0, 1.0f,
                         FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)0),
                         FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)0), ANIMMODE_ONCE, -3.0f);
            self->actor.speed = 0.0f;
            FUN_003798e8(self);
        }
    }

    if (self->baseHeight + 100.0f < self->actor.world.pos.y) {
        self->actor.speed = 0.0f;
        EnFamos_SetupChase(self);
    }
}
#endif
}
