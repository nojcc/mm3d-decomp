/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjimb/z_en_bomjimb.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and ABS where mm has ABS_ALT. */
#include "game/actors/En_Bomjimb/z_en_bomjimb.h"

extern "C" {

void func_80C0201C(EnBomjimb* self, PlayState* play) {
    s16 abs = ABS(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y));

    self->unk_290 = 0;
    if ((self->actor.xzDistToPlayer < 200.0f) && (abs < 0x61A8)) {
        self->unk_290 = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
        if (self->unk_290 > 10000) {
            self->unk_290 = 10000;
        } else if (self->unk_290 < -10000) {
            self->unk_290 = -10000;
        }
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_2CA = 10;
        self->actionFunc = func_80C02A14;
    } else {
        Actor_OfferTalk(&self->actor, play, 40.0f);
    }
}
}
