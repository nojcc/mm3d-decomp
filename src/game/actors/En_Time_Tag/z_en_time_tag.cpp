/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Time_Tag/z_en_time_tag.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the second argument
 * MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h). */
#include "game/actors/En_Time_Tag/z_en_time_tag.h"

extern "C" {

void EnTimeTag_SoaringEngraving_StartCutscene(EnTimeTag* self, PlayState* play) {
    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->actor.csId, 1);
    } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_Start(self->actor.csId, &self->actor);
        self->actionFunc = EnTimeTag_SoaringEngraving_GetSong;
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}

void EnTimeTag_SoaringEngraving_SubsequentInteraction(EnTimeTag* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        self->actionFunc = EnTimeTag_SoaringEngraving_Wait;
    }
}
}
