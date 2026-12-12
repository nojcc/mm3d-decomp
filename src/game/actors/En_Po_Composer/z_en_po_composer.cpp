/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Composer/z_en_po_composer.c.
 * EnPoComposer_StartCutscene. `this` is `self`. CutsceneManager_IsNext's second argument is 0 and
 * CutsceneManager_Queue's is 1. EnPoComposer_SetupStartedCutscene is the action store. */
#include "game/actors/En_Po_Composer/z_en_po_composer.h"

extern "C" {

void EnPoComposer_StartCutscene(EnPoComposer* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->csIds[self->sharpCsNum], 0)) {
        CutsceneManager_Start(self->csIds[self->sharpCsNum], &self->actor);
        self->actionFunc = EnPoComposer_StartedCutscene;
    } else {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        CutsceneManager_Queue(self->csIds[self->sharpCsNum], 1);
    }
}
}
