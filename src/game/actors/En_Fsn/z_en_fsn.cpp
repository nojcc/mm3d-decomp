/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fsn/z_en_fsn.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's
 * CutsceneManager_Queue and CutsceneManager_IsNext, which take a second argument (1 and 0). FUN_00398828 is mm's
 * EnFsn_PlayerCannotBuy; other game functions share its code, so it keeps an address name. */
#include "game/actors/En_Fsn/z_en_fsn.h"

extern "C" {

void EnFsn_LookToShelf(EnFsn* self, PlayState* play) {
    if (self->cutsceneState == ENFSN_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        self->csId = self->lookToShelfCsId;
        CutsceneManager_Queue(self->csId, 1);
        self->cutsceneState = ENFSN_CUTSCENESTATE_WAITING;
    } else if (self->cutsceneState == ENFSN_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENFSN_CUTSCENESTATE_PLAYING;
            EnFsn_UpdateCursorPos(self, play);
            self->actionFunc = EnFsn_BrowseShelf;
            Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
}

void FUN_00398828(EnFsn* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->actionFunc = self->prevActionFunc;
        Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
    }
}
}
