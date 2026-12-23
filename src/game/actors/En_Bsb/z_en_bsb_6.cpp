/* armcc 5.04 b82 matched TU. */
/* func_80C0CD04 (0x46C508): func_80C0CD04: falls once its animation 24 ends, and starts it after the 23. Written from
 * the game's code. */
#include "global.h"
#include "game/actors/En_Bsb/z_en_bsb.h"

extern "C" {

void func_80C0CD04(EnBsb* self, PlayState* play) {
    if (self->animIndex == 24 && FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        self->actor.flags &= ~0x8000000;
        self->unk_0294 = 15;
        self->actor.gravity = -2.0f;
        func_80C0C86C(self);
        return;
    }
    if (self->animIndex == 23) {
        EnBsb_ChangeAnim(self, 24, -2.0f);
    }
}
}
