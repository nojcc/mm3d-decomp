/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dt/z_en_dt.c.
 * EnDt_Update, by the update slot of the actor's profile (0x674ECC), with EnDt_UpdateHeadRotate inlined. `this` is
 * `self`. MM3D's: the crowd is a sound of the actor and the fanfare player is stopped once it ends (0x355104 to
 * 0x355188), the blink timer runs at 30 frames a second (0x355244), and while the meeting is viewed the focus is 11
 * further along z (0x3552C4). */
#include "game/actors/En_Dt/z_en_dt.h"
#include "z3Daudio.h"

extern "C" {

#ifdef NON_MATCHING
// 7 words off: the game passes the other copy of the actor in two calls (0x355098, 0x355130), and two instructions are
// in the other order (0x355308).
static void EnDt_UpdateHeadRotate(EnDt* self) {
    s32 yaw = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y));

    self->headRotTarget.y = 0;
    if (yaw < 0x4E20) {
        self->headRotTarget.y = BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y);

        if (self->headRotTarget.y > 0x2710) {
            self->headRotTarget.y = 0x2710;
        } else if (self->headRotTarget.y < -0x2710) {
            self->headRotTarget.y = -0x2710;
        }
    }
}

void EnDt_Update(Actor* thisx, PlayState* play) {
    EnDt* self = (EnDt*)thisx;

    SkelAnime_Update(&self->skelAnime);
    Actor_SetScale(thisx, 0.01f);

    if ((self->state != EN_DT_NPC_STATE_WAIT_FINAL_NIGHT_TALK) &&
        (self->state != EN_DT_NPC_STATE_DONE_FINAL_NIGHT_TALK) && (gCommonData.save.day == 3) &&
        gCommonData.save.isNight) {
        FUN_004d1c88(self, play);
    }

    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RESOLVED_MAYOR_MEETING) &&
        ((gCommonData.save.day != 3) || ((gCommonData.save.day == 3) && !gCommonData.save.isNight))) {
        Actor_PlaySfx(thisx, NA_SE_EV_CROWD);
    } else if (FUN_0018eab8(SEQ_PLAYER_FANFARE) == NA_BGM_MAYORS_OFFICE) {
        SeqPlayerMgr::Get().StopSequence(SEQ_PLAYER_FANFARE, 23, 1);
    }

    DECR(self->blinkTimer);
    DECR(self->timer);

    if (self->meetingFinished) {
        EnDt_UpdateHeadRotate(self);
    }

    if (!self->disableBlinking && (self->blinkTimer == 0)) {
        self->eyeTexIndex++;
        if (self->eyeTexIndex > EN_DT_EYE_TEXTURE_CLOSED) {
            self->eyeTexIndex = EN_DT_EYE_TEXTURE_SHOCK;
            self->blinkTimer = ((s32)Rand_ZeroFloat(60.0f) + 20) * 3.0f * 0.5f + 0.5f;
        }
    }

    self->actionFunc(self, play);

    self->actor.shape.rot.y = self->actor.world.rot.y;
    Math_SmoothStepToS(&self->headRotValue.y, self->headRotTarget.y, 1, 3000, 0);

    Actor_SetFocus(thisx, 60.0f);
    if (self->state == EN_DT_NPC_STATE_VIEWING_MEETING) {
        self->actor.focus.pos.z += 11.0f;
    }
    Actor_MoveWithGravity(thisx);

    Collider_UpdateCylinder(thisx, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
#endif
}
