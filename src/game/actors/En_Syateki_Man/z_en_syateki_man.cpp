/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Syateki_Man/z_en_syateki_man.c.
 * EnSyatekiMan_Swamp_GiveReward. MM3D's: after the text starts, the text id is queued as notebook
 * event 0x15. */
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

void EnSyatekiMan_Swamp_GiveReward(EnSyatekiMan* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if ((CURRENT_DAY == 3) && (CURRENT_TIME > CLOCK_TIME(12, 0))) {
            Message_StartTextbox(play, 0xA36, &self->actor);
            self->prevTextId = 0xA36;
        } else {
            Message_StartTextbox(play, 0xA37, &self->actor);
            self->prevTextId = 0xA37;
        }

        Message_BombersNotebookQueueEvent(play, 0x15, self->prevTextId);
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->score = 0;
        self->shootingGameState = SG_GAME_STATE_NONE;
        self->actionFunc = EnSyatekiMan_Swamp_Talk;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 500.0f, PLAYER_IA_MINUS1);
    }
}
}
