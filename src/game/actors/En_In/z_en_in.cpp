/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_In/z_en_in.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and FUN_003b9678's talk radius,
 * which is 9999 in MM3D where the N64 game has 200. */
#include "game/actors/En_In/z_en_in.h"

extern "C" {

void func_808F395C(EnIn* self, PlayState* play) {
    if (self->unkF78 == WEEKEVENTREG_HORSE_RACE_STATE_END) {
        self->actionFunc = func_808F5A94;
    }
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = func_808F5A34;
        self->unkF54 = 1;
    } else {
        Actor_OfferTalk(&self->actor, play, 200.0f);
    }
}

void FUN_003b9678(EnIn* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->unkF54 = 1;
        self->actionFunc = func_808F5A94;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 9999.0f, PLAYER_IA_MINUS1);
    }
}
void func_808F3690(EnIn* self, PlayState* play) {
    s16 sp36;
    Vec3f sp28;

    Math_SmoothStepToF(&self->actor.speed, 1.0f, 0.4f, 1000.0f, 0.0f);
    sp36 = self->actor.speed * 400.0f;
    if (SubS_CopyPointFromPath(self->path, self->unk244, &sp28) && SubS_MoveActorToPoint(&self->actor, &sp28, sp36)) {
        self->unk244++;
        if (self->unk244 >= self->path->count) {
            self->unk244 = 0;
        }
    }
}
}
