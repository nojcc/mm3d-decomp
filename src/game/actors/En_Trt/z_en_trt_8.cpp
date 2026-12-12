/* NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * EnTrt_Hello. `this` is `self`. The B-button end test is absent. Text id 0x835 sets bit 2 of
 * save.unk_12D1. Text id 0x834, once the mushroom was given and the free blue potion was not,
 * continues at 0x881 into FUN_0026acb0; otherwise it starts shopping, mm's EnTrt_StartShopping.
 * CutsceneManager_IsNext's second argument is 0 and CutsceneManager_Queue's is 1. */
#include "game/actors/En_Trt/z_en_trt.h"

#define NA_SE_SY_MESSAGE_PASS 0x1000784 // SFX_FLAG folded in

extern "C" {

#ifdef NON_MATCHING
// 21 off, the game's length. The cutscene, the 0x835 bit and both text paths match. play is in r8, the
// talk state in r6 and the this+0xF00 base in r7; the game keeps play in r6, the state in r7 and the base in r8.
void EnTrt_Hello(EnTrt* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (self->cutsceneState == ENTRT_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENTRT_CUTSCENESTATE_PLAYING;
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
    if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->textId == 0x835) {
            gCommonData.save.unk_12D1 |= 2;
        }
        Audio_PlaySfx(NA_SE_SY_MESSAGE_PASS);
        if ((self->textId == 0x834) && CHECK_WEEKEVENTREG(WEEKEVENTREG_GAVE_KOTAKE_MUSHROOM) &&
            !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_FREE_BLUE_POTION) && (self->flags & ENTRT_GIVEN_MUSHROOM)) {
            self->prevActionFunc = EnTrt_FaceShopkeeper;
            Message_ContinueTextbox(play, 0x881);
            self->textId = 0x881;
            self->stickLeftPrompt.isEnabled = false;
            self->stickRightPrompt.isEnabled = false;
            self->drawCursor = 0;
            self->actionFunc = FUN_0026acb0;
        } else {
            Message_ContinueTextbox(play, 0x83E);
            self->stickLeftPrompt.isEnabled = false;
            self->stickRightPrompt.isEnabled = true;
            self->actionFunc = EnTrt_FaceShopkeeper;
        }
    }
}
#endif
}
