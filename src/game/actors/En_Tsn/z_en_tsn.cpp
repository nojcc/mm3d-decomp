/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tsn/z_en_tsn.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Tsn/z_en_tsn.h"

extern "C" {

void EnTsn_Seahorse_RemoveFromFishbowl(EnTsn* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        Message_StartTextbox(play, 0x107D, NULL);
        Actor_Kill(&self->actor);
    }
}

void EnTsn_Seahorse_Talk(EnTsn* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        self->actionFunc = EnTsn_Seahorse_Idle;
        CutsceneManager_Stop(self->actor.csId);
    }
}
}
