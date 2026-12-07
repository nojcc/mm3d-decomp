/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

void EnTrt_Goodbye(EnTrt* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (self->textId) {
            case 0x886:
                self->textId = 0x887;
                Message_ContinueTextbox(play, self->textId);
                break;

            case 0x887:
            case 0x88B:
                EnTrt_EndInteraction(play, self);
                break;

            default:
                break;
        }
    }
}

// MM3D's frame counts: 30 and 6 where mm has 20 and 3; it tests the eye index against 3, mm against 2.
void EnTrt_NodOff(EnTrt* self) {
    s16 decr = self->blinkTimer - 1;
    s16 eyeTexIndex;

    if (decr != 0) {
        self->blinkTimer = decr;
        return;
    }
    eyeTexIndex = self->eyeTexIndex + 1;
    if (eyeTexIndex >= 3) {
        self->eyeTexIndex = 1;
        self->blinkTimer = 30;
    } else {
        self->eyeTexIndex = eyeTexIndex;
        self->blinkTimer = 6;
    }
}
#ifdef NON_MATCHING
// 3 words off: MM3D computes &play->msgCtx into r0 for Message_GetState and copies it to r7, where this computes it
// in r7 (with &play->msgCtx in place of the local, r7 and r8 swap and it is 5 off). MM3D closes the text through the
// message window (FUN_001ccdc4) where mm sets msgCtx.msgMode, and its text id is 0x972 where mm's is 0x83C.
void EnTrt_TryToGiveRedPotion(EnTrt* self, PlayState* play) {
    MessageContext* msgCtx = &play->msgCtx;

    if ((Message_GetState(msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->textId == 0x972) {
            if (Inventory_HasEmptyBottle()) {
                if (self->cutsceneState == ENTRT_CUTSCENESTATE_PLAYING) {
                    CutsceneManager_Stop(self->csId);
                    self->cutsceneState = ENTRT_CUTSCENESTATE_STOPPED;
                }
                FUN_001ccdc4(MessageMgr_Get()->window, msgCtx, MSGMODE_TEXT_CLOSING);
                play->msgCtx.stateTimer = 4;
                self->actionFunc = EnTrt_GiveRedPotionForKoume;
            } else {
                self->prevTextId = self->textId;
                self->textId = 0x88E;
                SET_WEEKEVENTREG(WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_SHOP);
                Message_StartTextbox(play, self->textId, &self->actor);
                self->actionFunc = EnTrt_EndConversation;
            }
        } else {
            self->textId = 0x972;
            Message_StartTextbox(play, self->textId, &self->actor);
        }
    }
}
#endif
}
