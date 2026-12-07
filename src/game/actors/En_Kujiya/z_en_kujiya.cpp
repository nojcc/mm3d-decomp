/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kujiya/z_en_kujiya.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's timings:
 * EnKujiya_TurnToOpen waits 30 frames (mm's 20) and its cutscene calls take a second argument. */
#include "game/actors/En_Kujiya/z_en_kujiya.h"

extern "C" {

void EnKujiya_FinishGivePrize(EnKujiya* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        EnKujiya_SetupWait(self);
    }
}

void EnKujiya_TurnToOpen(EnKujiya* self, PlayState* play) {
    if (self->actor.csId != CS_ID_NONE) {
        if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        } else {
            CutsceneManager_Queue(self->actor.csId, 1);
        }
    }

    if (!Math_SmoothStepToS(&self->actor.shape.rot.y, 0x7555, 0xA, 0x16C, 0x16C)) {
        if (self->timer > 30) {
            if (CutsceneManager_GetCurrentCsId() == self->actor.csId) {
                CutsceneManager_Stop(self->actor.csId);
            }
            EnKujiya_SetupWait(self);
        } else {
            self->timer++;
        }
    } else {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_WINDMILL_LEVEL);
    }
}
}
