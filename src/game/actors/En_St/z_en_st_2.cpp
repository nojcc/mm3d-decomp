/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_St/z_en_st.c.
 * func_808A5CCC. `this` is `self`. func_808A5BEC is inlined. The spin is mm's 0x2AA8 times 2/3, and the
 * turn starts below 12 rather than 8. The roll timer is 12 (24 while unk_18C's low bit is set) and the
 * gap is 45, mm's 8, 16 and 30. */
#include "game/actors/En_St/z_en_st.h"

#define NA_SE_EN_STALTU_ROLL 0x10004EC

extern "C" {

static s16 func_808A5BEC(EnSt* self) {
    s16 ret;

    if (!(self->unk_18C & 4) || (self->actor.xzDistToPlayer > 180.0f)) {
        ret = self->actor.home.rot.y;
    } else {
        ret = self->actor.yawTowardsPlayer;
        if (DECR(self->unk_30E) == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_STALTU_ROLL);
            self->unk_18C ^= 2;
            self->unk_310 = 12;
            if (self->unk_18C & 1) {
                self->unk_310 *= 2;
            }
            self->unk_30E = 45;
        }
        if (self->unk_18C & 2) {
            ret = BINANG_ROT180(ret);
        }
    }
    return ret;
}

void func_808A5CCC(EnSt* self) {
    if (self->unk_310 != 0) {
        self->unk_310--;
    }
    if (self->unk_310 < 12) {
        Math_ApproachS(&self->actor.world.rot.y, func_808A5BEC(self), 3, 0x1FFE);
    } else {
        self->actor.world.rot.y += 0x2AA8 * 2 / 3;
    }
    self->actor.shape.rot.y = self->actor.world.rot.y;
    if (DECR(self->unk_310) == 0) {
        self->unk_18C &= ~1;
    }
}
}
