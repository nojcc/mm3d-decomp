/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dnp/z_en_dnp.c. Function bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's: once the talk is accepted, func_80B3D338 queues the Bombers' Notebook events 0xFF
 * and 0x100 with the actor's textId. */
#include "game/actors/En_Dnp/z_en_dnp.h"

extern "C" {

void func_80B3D2D4(EnDnp* self, PlayState* play) {
    if (self->unk_F0C & 0x20) {
        Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x3, 0x2AA8);
    } else {
        Math_ApproachS(&self->actor.shape.rot.y, self->actor.world.rot.y, 0x3, 0x2AA8);
    }
}

void func_80B3D338(EnDnp* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((self->unk_F16 != 0) && (Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING)) {
        Actor_Kill(&self->actor);
        return;
    }

    if (self->unk_F16 == 0) {
        if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            self->unk_F16 = 1;
            Message_BombersNotebookQueueEvent(play, 0xFF, self->actor.textId);
            Message_BombersNotebookQueueEvent(play, 0x100, self->actor.textId);
        } else {
            self->actor.textId = 0x971;
            player->actor.textId = self->actor.textId;
            Actor_OfferTalkExchange(&self->actor, play, 9999.9f, 9999.9f, PLAYER_IA_MINUS1);
        }
    }
}
}
