/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_St/z_en_st.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_808A576C's
 * effect timers are 1.5 times mm's (the random ones rounded, x * 3.0f / 2.0f + 0.5f; the frozen one 120, mm's 80).
 */
#include "game/actors/En_St/z_en_st.h"

extern "C" {

#ifdef NON_MATCHING
// 25 words off: the float constants' registers (the game keeps 0.5f in s18 and 10.0f in s16, armcc the other way
// round) and 0x1555, which the game loads from the pool where armcc derives it from the % 12 reciprocal.
s32 func_808A576C(EnSt* self) {
    s32 i;
    s16 phi_s2 = (s16)(TRUNCF_BINANG(Rand_ZeroOne() * 1000.0f) % 12) * 0x1555;

    for (i = 0; i < ENST_BODYPART_MAX; i++, phi_s2 += 0x1555) {
        if (self->drawDmgEffType != ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
            self->unk_31C[i] = ((Rand_ZeroOne() * 16.0f) + 8.0f) * 3.0f / 2.0f + 0.5f;
        } else {
            self->unk_31C[i] = 120;
        }
        self->unk_334[i] = self->unk_31C[i];
        self->drawDmgEffFrozenSteamScales[i] = 0.90000004f;

        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FIRE) || (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_BLUE_FIRE)) {
            self->bodyPartsPos[i].y = ((Rand_ZeroOne() - 0.5f) * 40.0f) - 10.0f;
        } else {
            self->bodyPartsPos[i].y = ((Rand_ZeroOne() - 0.5f) * 30.0f) + 10.0f;
        }

        self->bodyPartsPos[i].x = Math_SinS(phi_s2) * 18.0f;
        self->bodyPartsPos[i].z = Math_CosS(phi_s2) * 18.0f;
    }

    self->unk_31A = 1;
    return false;
}
#endif
}
