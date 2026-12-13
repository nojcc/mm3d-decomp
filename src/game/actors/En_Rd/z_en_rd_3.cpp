/* armcc 5.04 b82. NON_MATCHING: see EnRd_GrabFail. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rd/z_en_rd.c.
 * EnRd_GrabFail, in its own unit so the one-caller statics in the other redead units stay inlined.
 * MM3D's: the skeleton update is FUN_004cfab0. The turn-away setup is inlined, and it clears unk_281,
 * which mm's setup does not. The walk is index 15. The last frame is kept as an s32. */
#include "game/actors/En_Rd/z_en_rd.h"

extern "C" {

static void EnRd_SetupTurnAwayAndShakeHead(EnRd* self) {
    s32 endFrame = FUN_00240c08(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_WALK);

    self->skeleton.unk_89 = 0;
    FUN_0046bf8c(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_WALK, 0.5f, 0.0f, endFrame,
                 ANIMMODE_LOOP_INTERP, -4.0f);
    self->action = EN_RD_ACTION_TURNING_AWAY_AND_SHAKING_HEAD;
    self->headShakeTimer = 0;
    self->actionFunc = EnRd_TurnAwayAndShakeHead;
}

#ifdef NON_MATCHING
// 12 off, one short. The turn-away setup reuses the smooth-step zero for skeleton.unk_89, where the game
// materialises a fresh zero.
void EnRd_GrabFail(EnRd* self, PlayState* play) {
    if (self->actor.speed < 0.0f) {
        self->actor.speed += 0.15f;
    }
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Math_SmoothStepToS(&self->headRotY, 0, 1, 0x12C, 0);
    Math_SmoothStepToS(&self->torsoRotY, 0, 1, 0x12C, 0);
    if (FUN_004cfab0(&self->skeleton.skelAnime)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        EnRd_SetupTurnAwayAndShakeHead(self);
    }
}
#endif
}
