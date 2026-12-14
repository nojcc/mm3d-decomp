/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Composer/z_en_po_composer.c.
 * EnPoComposer_StartCutscene. `this` is `self`. CutsceneManager_IsNext's second argument is 0 and
 * CutsceneManager_Queue's is 1. EnPoComposer_SetupStartedCutscene is the action store.
 * EnPoComposer_Appear waits 48 frames (mm's 32) and turns by 0xAAB (mm's 0x1000), then
 * FUN_004e39d8 plays the still animation. */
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

static void EnPoComposer_SetupIdleStill(EnPoComposer* self) {
    FUN_004e39d8(&self->skelAnime, sEnPoComposerAnimationInfo, POE_COMPOSER_ANIM_STILL);
    self->actionFunc = EnPoComposer_IdleStill;
}

void EnPoComposer_Appear(EnPoComposer* self, PlayState* play) {
    self->actionTimer++;
    self->actor.shape.rot.y += (s16)(s32)(0x1000 * 2.0f / 3.0f + 0.5f);
    if (self->actionTimer == 32 * 3 / 2) {
        EnPoComposer_SetupIdleStill(self);
    }
}
}
