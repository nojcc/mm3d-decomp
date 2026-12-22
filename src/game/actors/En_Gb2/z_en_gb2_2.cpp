/* armcc 5.04 b82 matched TU. */
/* FUN_002693e4 (0x2693E4): mm's func_80B10924: gives the piece of heart, or a purple rupee once it has been given.
 * Written from the game's code. */
#include "global.h"
#include "z_en_gb2.h"

extern "C" {

void FUN_002693e4(EnGb2* self, PlayState* play) {
    s32 getItemId;

    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(54, 0x40))) {
        getItemId = GI_RUPEE_PURPLE;
    } else {
        getItemId = GI_HEART_PIECE;
    }
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        if (getItemId == GI_HEART_PIECE) {
            SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(54, 0x40));
        }
        self->actionFunc = func_80B109DC;
    } else {
        Actor_OfferGetItem(&self->actor, play, getItemId, 300.0f, 300.0f);
    }
}
}
