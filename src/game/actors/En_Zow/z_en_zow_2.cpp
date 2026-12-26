/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zow/z_en_zow.c.
 * func_80BDD350, in its own unit so the matched func_80BDD79C stays put.
 * The dive speed stays -4, and the water lines stay 120 and 180. The counter test is `> 5`,
 * as in func_80BDD79C. */
#include "game/actors/En_Zow/z_en_zow.h"

#define NA_SE_EV_DIVE_WATER 0x100025F

extern "C" {

#ifdef NON_MATCHING
// 18 off, one short. The game hoists a base at skelAnime+0x3C and reaches playSpeed from it; this uses
// playSpeed's offset from the actor.
void func_80BDD350(EnZow* self, PlayState* play) {
    if (self->unk_2CA & 2) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_DIVE_WATER);
        func_80BDCDA8(self, self->unk_2D0);
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        self->skelAnime.unk_3C.playSpeed = 0.0f;
        self->actor.velocity.y = -4.0f;
    }

    if (self->actor.depthInWater > 120.0f) {
        Math_ApproachF(&self->actor.velocity.y, 0.0f, 0.4f, 0.6f);
        if (self->actor.velocity.y > -0.1f) {
            self->actor.velocity.y = 0.0f;
            self->actionFunc = func_80BDD79C;
        }
    }

    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->actor.depthInWater > 180.0f)) {
        self->actor.velocity.y = 0.0f;
        self->actionFunc = func_80BDD79C;
    }

    if (self->skelAnime.unk_3C.playSpeed <= 0.0f) {
        if (self->unk_2CE > 5) {
            self->unk_2CE -= 5;
            return;
        } else {
            self->unk_2CE = 0;
        }
    }
}
#endif
}
