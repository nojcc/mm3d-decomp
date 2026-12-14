/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dno/z_en_dno.c.
 * func_80A72598, in its own unit so the matched functions in z_en_dno.cpp stay as they are.
 * `this` is `self`. func_80A7256C is the offer, defined above so it inlines. */
#include "game/actors/En_Dno/z_en_dno.h"

extern "C" {

static void func_80A7256C(EnDno* self, PlayState* play) {
    Actor_OfferTalkExchange(&self->actor, play, self->actor.xzDistToPlayer, self->actor.playerHeightRel,
                            PLAYER_IA_MINUS1);
}

void func_80A72598(EnDno* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        func_80A725E0(self, play);
    } else {
        func_80A7256C(self, play);
    }
}
}
