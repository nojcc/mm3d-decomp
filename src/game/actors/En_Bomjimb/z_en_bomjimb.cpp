/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjimb/z_en_bomjimb.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, ABS where mm has ABS_ALT
 * (func_80C0201C), and MM3D's func_80C02BCC: it holds the player with freezeTimer 5 where mm's is 3 (20 fps to 30
 * fps), and when the player walks away it calls func_80C01FD4 once unk_2C8 is 3 or more, where mm always calls
 * func_80C01494. */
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

void func_80C02BCC(EnBomjimb* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 1, 0x1388, 0);
    if (self->unk_2C0 == 0) {
        player->actor.freezeTimer = 5;
        if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
            Message_CloseTextbox(play);
            self->unk_2C0 = 1;
            player->stateFlags1 &= ~PLAYER_STATE1_10000000;
        }
    } else if (self->actor.xzDistToPlayer > 200.0f) {
        if (self->unk_2C8 < 3) {
            func_80C01494(self);
        } else {
            func_80C01FD4(self);
        }
    }
}
}
