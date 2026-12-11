/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hg/z_en_hg.c.
 * EnHg_PlayCutscene in its own unit: it inlines EnHg_SetupHandleCutscene. CutsceneManager_IsNext and
 * CutsceneManager_Queue take MM3D's second argument, 0 and 1. */
#include "game/actors/En_Hg/z_en_hg.h"

extern "C" {

static void EnHg_SetupHandleCutscene(EnHg* self) {
    self->csIdList[3] = 99;
    self->csIdList[2] = 0;
    self->actionFunc = EnHg_HandleCutscene;
}

void EnHg_PlayCutscene(EnHg* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->csIdList[self->csIdIndex], 0)) {
        CutsceneManager_Start(self->csIdList[self->csIdIndex], &self->actor);
        EnHg_SetupHandleCutscene(self);
    } else {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        CutsceneManager_Queue(self->csIdList[self->csIdIndex], 1);
    }
}
}
