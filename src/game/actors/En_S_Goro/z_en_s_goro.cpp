/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_S_Goro/z_en_s_goro.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's in
 * EnSGoro_SpringShrineGoron_Talk: mm's `msgMode = MSGMODE_TEXT_CLOSING; stateTimer = 4;` is
 * FUN_001d17fc(MessageMgr_Get()->window, 1).
 * EnSGoro_WinterShrineGoron_Talk reads the message state into a local, `u8 talkState`, as mm's EnSGoro_ShopGoron_Talk
 * does; mm's EnSGoro_WinterShrineGoron_Talk compares the call's result directly.
 */
#include "game/actors/En_S_Goro/z_en_s_goro.h"

extern "C" {

void EnSGoro_ShopGoron_FinishTransaction(EnSGoro* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, self->textId, &self->actor);
        self->actionFunc = EnSGoro_ShopGoron_Talk;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}

void EnSGoro_SpringShrineGoron_Talk(EnSGoro* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->actionFlags & EN_S_GORO_ACTIONFLAG_LASTMESSAGE) {
            self->actionFlags &= ~EN_S_GORO_ACTIONFLAG_LASTMESSAGE;
            self->actionFlags &= ~EN_S_GORO_ACTIONFLAG_ENGAGED;
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            self->actionFunc = EnSGoro_SpringShrineGoron_Idle;
            return;
        }
        self->textId = EnSGoro_ShrineGoron_NextTextId(self, play);
        Message_StartTextbox(play, self->textId, &self->actor);
    }
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}

void EnSGoro_WinterShrineGoron_Talk(EnSGoro* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if ((talkState == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        if (self->actionFlags & EN_S_GORO_ACTIONFLAG_LASTMESSAGE) {
            self->actionFlags &= ~EN_S_GORO_ACTIONFLAG_LASTMESSAGE;
            self->actionFlags &= ~EN_S_GORO_ACTIONFLAG_ENGAGED;
            self->actionFunc = EnSGoro_WinterShrineGoron_Idle;
            return;
        }
        self->textId = EnSGoro_ShrineGoron_NextTextId(self, play);
        Message_StartTextbox(play, self->textId, &self->actor);
    }
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}
}
