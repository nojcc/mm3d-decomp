/* armcc 5.04 b82 matched TU. */
/* FUN_0057bdbc (0x57BDBC): mm's EnKitan_OfferPrize: gives a heart piece the first time, then a rupee. Written from the
 * game's code. */
#include "global.h"
#include "game/actors/En_Kitan/z_en_kitan.h"

extern "C" {

void FUN_0057bdbc(Actor* thisx, PlayState* play) {
    EnKitan* self = (EnKitan*)thisx;
    s32 getItemId;

    FUN_004cfab0(&self->skelAnime);
    if (Actor_HasParent(&self->actor, play)) {
        getItemId = 12;
        if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(79, 0x80))) {
            getItemId = 207;
        }
        Message_BombersNotebookQueueEvent(play, 138, getItemId);
        Message_BombersNotebookQueueEvent(play, 139, getItemId);
        self->actor.parent = NULL;
        self->actionFunc = EnKitan_WaitForPrizeTextboxClosed;
        SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(79, 0x80));
    } else if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(79, 0x80))) {
        Actor_OfferGetItem(&self->actor, play, 186, 2000.0f, 1000.0f);
    } else {
        Actor_OfferGetItem(&self->actor, play, 12, 2000.0f, 1000.0f);
    }
}
}
