/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma4/z_en_ma4.c.
 * Its own unit: EnMa4_SetupDialogueHandler is static in z_en_ma4.cpp and inlined into the matched
 * EnMa4_EndEponasSongCs. EnMa4_SetupEponasSongCs is static, so it is inlined. CutsceneManager_IsNext's
 * second argument is 0 and CutsceneManager_Queue's is 1. `this` is `self`. */
#include "game/actors/En_Ma4/z_en_ma4.h"

extern "C" {

static void EnMa4_SetupEponasSongCs(EnMa4* self) {
    self->animTimer = 0;
    self->actionFunc = EnMa4_EponasSongCs;
}

void EnMa4_BeginEponasSongCs(EnMa4* self, PlayState* play) {
    s16 csId = self->actor.csId;

    if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_Start(csId, &self->actor);
        EnMa4_SetupEponasSongCs(self);
    } else {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        CutsceneManager_Queue(csId, 1);
    }
}
}
