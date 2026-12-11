/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bsb/z_en_bsb.c.
 * func_80C0D9B4 in its own unit so it does not reschedule the matched functions in z_en_bsb.cpp. Setting the
 * transition also clears play->unk_C535. */
#include "game/actors/En_Bsb/z_en_bsb.h"

extern "C" {

void func_80C0D9B4(EnBsb* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        play->nextEntrance = Entrance_CreateFromSpawn(5);
        gCommonData.nextCutsceneIndex = 0;
        play->transitionTrigger = TRANS_TRIGGER_START;
        play->transitionType = TRANS_TYPE_FADE_BLACK;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
        self->subCamId = SUB_CAM_ID_DONE;
    }
}
}
