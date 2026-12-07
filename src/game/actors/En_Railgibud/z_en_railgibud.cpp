/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Railgibud/z_en_railgibud.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: in mm's
 * EnRailgibud_GrabFail (FUN_0045d990: the game has two copies of its code) the speed recovers by 0.1f a frame (mm's
 * 0.15f, scaled to 30 frames a second), and Animation_OnFrame is FUN_004cfac0(skel, endFrame, 2/3);
 * EnRailgibud_SetupTurnAwayAndShakeHead also clears unk_2D9 after the timer and changes the animation with the second
 * copy of Actor_ChangeAnimationByInfo. The setup is static (MM3D inlines it). The copy is EnRailgibud's by its
 * layout: headRot sits 0x12 before the timer, as in mm's EnRailgibud (EnTalkGibud's is 0xC). */
#include "game/actors/En_Railgibud/z_en_railgibud.h"

extern "C" {

static void EnRailgibud_SetupTurnAwayAndShakeHead(EnRailgibud* self) {
    self->headShakeTimer = 0;
    self->unk_2D9 = 0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnRailgibudAnimationInfo, EN_RAILGIBUD_ANIM_WALK);
    self->actionFunc = EnRailgibud_TurnAwayAndShakeHead;
}

void FUN_0045d990(EnRailgibud* self, PlayState* play) {
    if (self->actor.speed < 0.0f) {
        self->actor.speed += 0.1f;
    }

    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Math_SmoothStepToS(&self->headRot.y, 0, 1, 0x12C, 0);
    Math_SmoothStepToS(&self->torsoRot.y, 0, 1, 0x12C, 0);
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.endFrame, 2.0f / 3)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        EnRailgibud_SetupTurnAwayAndShakeHead(self);
    }
}
}
