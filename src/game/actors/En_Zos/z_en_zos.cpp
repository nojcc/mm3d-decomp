/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zos/z_en_zos.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's
 * EnZos_ChangeAnim and SkelAnime_Update copy. func_80BBAFFC morphs only out of the shortened playing animations
 * (MM3D only). */
#include "game/actors/En_Zos/z_en_zos.h"

extern "C" {

void func_80BBB2C4(EnZos* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0x124F, &self->actor);
        self->actionFunc = func_80BBB8AC;
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}

s32 func_80BBAFFC(EnZos* self, PlayState* play) {
    f32 morphFrames = 0.0f;

    if (FUN_004cfab0(&self->skelAnime)) {
        s16 nextAnim = TRUNCF_BINANG(Rand_ZeroFloat(4.0f));

        if ((self->animIndex == EN_ZOS_ANIM_PLAY_RIGHT_SHORTENED) ||
            (self->animIndex == EN_ZOS_ANIM_PLAY_LEFT_SHORTENED)) {
            morphFrames = -5.0f;
        }
        switch (nextAnim) {
            case 0:
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_PLAY_RIGHT, ANIMMODE_ONCE, false, morphFrames);
                break;

            case 1:
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_PLAY_LEFT, ANIMMODE_ONCE, false, morphFrames);
                break;

            case 2:
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_PLAY_RIGHT_SHORTENED, ANIMMODE_ONCE, false, morphFrames);
                break;

            default:
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_PLAY_LEFT_SHORTENED, ANIMMODE_ONCE, false, morphFrames);
                break;
        }
        return true;
    }
    return false;
}

void func_80BBC070(EnZos* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x1000, 0x200);
    self->actor.world.rot.y = self->actor.shape.rot.y;

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -5.0f);
                Message_CloseTextbox(play);
                self->actionFunc = func_80BBC14C;
                self->unk_2B6 |= 1;
            }
            break;

        case TEXT_STATE_CLOSING:
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -5.0f);
            self->actionFunc = func_80BBC14C;
            self->unk_2B6 |= 1;
            break;
    }
}

#ifdef NON_MATCHING
// 2 words off: MM3D saves thisx to r4 before play to r5; here the two moves come the other way round.
void EnZos_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnZos* self = (EnZos*)thisx;

    Actor_MoveWithGravity(&self->actor);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_UpdateBgCheckInfo(play, &self->actor, 10.0f, 10.0f, 30.0f, UPDBGCHECKINFO_FLAG_4);

    self->actionFunc(self, play);

    if (DECR(self->blinkTimer) == 0) {
        self->blinkTimer = Rand_S16Offset(60, 60);
    }

    self->eyeIndex = self->blinkTimer;
    if (self->eyeIndex >= 3) {
        self->eyeIndex = 0;
    }
}
#endif
}
