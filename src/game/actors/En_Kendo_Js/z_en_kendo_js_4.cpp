/* armcc 5.04 b82 matched TU. */
/* FUN_0042c290 (0x42C290): offers its prize, and once it is taken writes it in the notebook. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/En_Kendo_Js/z_en_kendo_js.h"

extern "C" {

void FUN_0042c290(EnKendoJs* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        s32 getItemId = 207;

        self->actor.parent = NULL;
        self->actionFunc = EnKendoJs_AwaitFinalMessage;
        if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(63, 0x20))) {
            getItemId = 12;
        }
        Message_BombersNotebookQueueEvent(play, 126, getItemId);
        Message_BombersNotebookQueueEvent(play, 127, getItemId);
    } else if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(63, 0x20))) {
        Actor_OfferGetItem(&self->actor, play, 186, 800.0f, 100.0f);
    } else {
        Actor_OfferGetItem(&self->actor, play, 12, 800.0f, 100.0f);
    }
}
}
