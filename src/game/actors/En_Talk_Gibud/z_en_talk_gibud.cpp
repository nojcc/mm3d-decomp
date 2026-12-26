/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Talk_Gibud/z_en_talk_gibud.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: in mm's
 * EnTalkGibud_GrabFail (FUN_00483338: the game has two copies of its code) the speed recovers by 0.1f a frame (mm's
 * 0.15f, scaled to 30 frames a second), and Animation_OnFrame is FUN_004cfac0(skel, endFrame, 2/3);
 * EnTalkGibud_SetupTurnAwayAndShakeHead also clears skelAnime.unk_89 after the timer and changes the animation with the
 * second copy of Actor_ChangeAnimationByInfo. The setup is static (MM3D inlines it). The copy is EnTalkGibud's by its
 * layout: headRot sits 0xC before the timer, as in mm's EnTalkGibud (EnRailgibud's is 0x12). */
#include "game/actors/En_Talk_Gibud/z_en_talk_gibud.h"

extern "C" {

static void EnTalkGibud_SetupTurnAwayAndShakeHead(EnTalkGibud* self) {
    self->headShakeTimer = 0;
    self->skelAnime.unk_89 = 0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnTalkGibudAnimationInfo, EN_TALK_GIBUD_ANIM_WALK);
    self->actionFunc = EnTalkGibud_TurnAwayAndShakeHead;
}

void FUN_00483338(EnTalkGibud* self, PlayState* play) {
    if (self->actor.speed < 0.0f) {
        self->actor.speed += 0.1f;
    }

    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Math_SmoothStepToS(&self->headRot.y, 0, 1, 0x12C, 0);
    Math_SmoothStepToS(&self->torsoRot.y, 0, 1, 0x12C, 0);
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        EnTalkGibud_SetupTurnAwayAndShakeHead(self);
    }
}
}
