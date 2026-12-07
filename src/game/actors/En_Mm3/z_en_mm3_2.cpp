/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mm3/z_en_mm3.c: func_80A6FEEC, which
 * calls func_80A6F9C8 out of line where z_en_mm3.cpp's func_80A6F2C8 inlines it. Body as mm's but for `this`, which
 * is `self` in C++ as in zeldaret/oot3d, and MM3D's Bombers' Notebook events: 11 and 53 for mm's MET_POSTMAN and
 * RECEIVED_POSTMAN_HP, then a third, 69, of MM3D's own, each with MM3D's third argument -1. */
#include "game/actors/En_Mm3/z_en_mm3.h"

extern "C" {

void func_80A6FEEC(EnMm3* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        Message_StartTextbox(play, 0x2794, &self->actor);
        self->unk_2B4 = 0x2794;
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_POSTMAN, -1);
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_POSTMAN_HP, -1);
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_69, -1);
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        func_80A6F9C8(self);
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 200.0f, PLAYER_IA_MINUS1);
    }
}
}
