/* armcc 5.04 b82 matched TU. */
/* FUN_00503628 (0x503628): offers the player item 186 until the player takes it. Written from the game's code. */
#include "game/actors/En_Sth/z_en_sth.h"

extern "C" {

void FUN_00503628(Actor* thisx, PlayState* play) {
    EnSth* self = (EnSth*)thisx;
    FUN_004cfab0(&self->skelAnime);
    if (Actor_HasParent(thisx, play)) {
        thisx->parent = NULL;
        self->actionFunc = EnSth_SwampSpiderHouseIdle;
        thisx->flags &= ~0x10000;
    } else {
        Actor_OfferGetItem(thisx, play, 186, 10000.0f, 50.0f);
    }
}
}
