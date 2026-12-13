/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjimb/z_en_bomjimb.c.
 * func_80C02570, in its own unit so the one-caller statics in the other unit stay inlined.
 * `this` is `self`. The run animation is index 19, and the play speed is 2.0. */
#include "game/actors/En_Bomjimb/z_en_bomjimb.h"

extern "C" {

void func_80C02570(EnBomjimb* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (func_80C012FC(self, play) || func_80C013B4(self) || func_80C013F0(self, play)) {
        return;
    }
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 1, 0x1388, 0);
    if (self->actor.xzDistToPlayer < 200.0f) {
        self->unk_2D6 = BINANG_ROT180(self->actor.yawTowardsPlayer);
        EnBomjimb_ChangeAnim(self, ENBOMJIMB_ANIM_RUN, 2.0f);
        self->actionFunc = func_80C0217C;
    } else if ((player->stateFlags3 == PLAYER_STATE3_1000000) || (self->actor.xzDistToPlayer > 410.0f)) {
        Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 1, 0xBB8, 0);
        func_80C01494(self);
    }
}
}
