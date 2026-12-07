/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Geg/z_en_geg.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's talk distance:
 * func_80BB30B4 offers to talk within 180 units where mm's limit is 150. */
#include "game/actors/En_Geg/z_en_geg.h"

extern "C" {

void func_80BB30B4(EnGeg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (player->transformation == PLAYER_FORM_GORON) {
            self->unk_496 = 0xD6A;
        } else if (Player_GetMask(play) == PLAYER_MASK_DON_GERO) {
            self->unk_496 = 0xD89;
        } else {
            self->unk_496 = 0xD6E;
        }
        Message_StartTextbox(play, self->unk_496, &self->actor);
        self->actionFunc = func_80BB27D4;
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    } else if (self->actor.xzDistToPlayer < 180.0f) {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalk(&self->actor, play, 180.0f);
    }
}
}
