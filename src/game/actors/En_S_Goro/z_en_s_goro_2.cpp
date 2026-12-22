/* armcc 5.04 b82 matched TU. */
/* FUN_0032f3c8 (0x32F3C8): pays for the goods once the player has them, else goes on giving them. Written from the
 * game's code. */
#include "z_en_s_goro.h"

extern "C" {

void FUN_0032f3c8(EnSGoro* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        Rupees_ChangeBy(-self->powderKegPrice);
        self->actionFunc = EnSGoro_ShopGoron_FinishTransaction;
    } else {
        Actor_OfferGetItem(&self->actor, play, 52, 300.0f, 300.0f);
    }
}
}
