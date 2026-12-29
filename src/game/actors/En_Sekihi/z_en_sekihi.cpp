/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Sekihi/z_en_sekihi.c: FUN_00431bd4, mm's EnSekihi_Update by the update slot of
 * the actor's profile (0x682D00). `this` is `self`. */
#include "game/actors/En_Sekihi/z_en_sekihi.h"

extern "C" {

void FUN_00431bd4(Actor* thisx, PlayState* play) {
    EnSekihi* self = (EnSekihi*)thisx;

    self->actionFunc(self, play);
}

#ifdef NON_MATCHING
// mm's func_80A44F40, with the choice and the text id read through their getters. 2 words off: how 0x1019 is compared
// (0x5863E8). It matches with a switch of one case, which has no reason but the generated code (CONTRIBUTING section
// 6).
void FUN_0058635c(EnSekihi* self, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_CHOICE:
            if (Message_ShouldAdvance(play) && (Message_GetCurrentTextId() == 0x1019)) {
                switch (Message_GetChoiceIndex()) {
                    case 0:
                        Audio_PlaySfx_MessageDecide();
                        Message_ContinueTextbox(play, 0x101A);
                        break;

                    case 1:
                        Audio_PlaySfx_MessageDecide();
                        Message_ContinueTextbox(play, 0x101B);
                        break;

                    case 2:
                        Audio_PlaySfx_MessageCancel();
                        Message_CloseTextbox(play);
                        self->actionFunc = (EnSekihiActionFunc)FUN_00311c68;
                        break;
                }
            }
            break;

        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x1018:
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    case 0x101A:
                    case 0x101B:
                        Message_CloseTextbox(play);
                        self->actionFunc = (EnSekihiActionFunc)FUN_00311c68;
                        break;
                }
            }
            break;
    }
}
#endif
}
