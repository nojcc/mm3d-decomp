/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kendo_Js/z_en_kendo_js.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the play state MM3D's
 * EnKendoJs_SetupMessageStateHandler takes (mm's takes the actor alone). */
#include "game/actors/En_Kendo_Js/z_en_kendo_js.h"

extern "C" {

#define ENKENDOJS_START_MSG(self, play, textId)       \
    Message_StartTextbox(play, textId, &self->actor); \
    self->curTextId = textId;

void EnKendoJs_AwaitFinalMessage(EnKendoJs* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWORDSMANS_SCHOOL_HEART_PIECE)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWORDSMANS_SCHOOL_HEART_PIECE);
            ENKENDOJS_START_MSG(self, play, 0x272F);
        } else {
            ENKENDOJS_START_MSG(self, play, 0x2730);
        }
        EnKendoJs_SetupMessageStateHandler(self, play);
        player->stateFlags1 &= ~PLAYER_STATE1_20;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 1000.0f, PLAYER_IA_MINUS1);
    }
}
}
