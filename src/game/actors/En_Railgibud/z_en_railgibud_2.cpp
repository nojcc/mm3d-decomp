/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Railgibud/z_en_railgibud.c.
 * EnRailgibud_TurnAwayAndShakeHead in its own unit: z_en_railgibud.cpp has statics.
 * The shake lasts 90 frames (mm's 60) and the sine's timer is scaled by 2/3, so the shake keeps mm's rate.
 * The walk speed is 0.4f * 2/3. playerStunWaitTimer is headShakeTimer: mm's two names are one union.
 * SetupWalkToHome is static: MM3D inlines it, and it clears skelAnime.unk_89.
 * EnRailgibud_TurnAwayAndShakeHead does not match yet (NON_MATCHING). */
#include "game/actors/En_Railgibud/z_en_railgibud.h"

extern "C" {

#ifdef NON_MATCHING
// 31 off, one short. armcc saves r6 and r7 and reuses that zero for the timer clear. The game saves neither and
// materialises the zero with mov r0, #0.
static void EnRailgibud_SetupWalkToHome(EnRailgibud* self) {
    self->skelAnime.unk_89 = 0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnRailgibudAnimationInfo, EN_RAILGIBUD_ANIM_WALK);
    self->actor.speed = 0.4f * 2.0f / 3.0f;
    self->actionFunc = EnRailgibud_WalkToHome;
}

void EnRailgibud_TurnAwayAndShakeHead(EnRailgibud* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.world.rot.y, BINANG_ROT180(self->actor.yawTowardsPlayer), 5, 0xDAC, 0xC8);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    if (self->headShakeTimer > 90) {
        EnRailgibud_SetupWalkToHome(self);
        self->headShakeTimer = 0;
    } else {
        self->headRot.y = Math_SinS(((self->headShakeTimer > 0) ? (s32)(self->headShakeTimer * 2.0f / 3.0f + 0.5f)
                                                                : (s32)(self->headShakeTimer * 2.0f / 3.0f - 0.5f)) *
                                    4000) *
                          (0x256F * ((90 - self->headShakeTimer) / 90.0f));
        self->headShakeTimer++;
    }
}
#endif
}
