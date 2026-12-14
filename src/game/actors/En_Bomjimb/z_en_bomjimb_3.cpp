/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjimb/z_en_bomjimb.c.
 * func_80C0250C. Its own unit: func_80C012E0 is static in z_en_bomjimb.cpp and inlined there. `this` is `self`.
 * The stores are speed, unk_2D6, then unk_2D4; mm sets unk_2D4 first. */
#include "game/actors/En_Bomjimb/z_en_bomjimb.h"

extern "C" {

static void func_80C012E0(EnBomjimb* self) {
    self->unk_2C0 = 0;
    self->unk_2AE = 0;
    self->unk_2B0 = 0;
    self->unk_2CC = 0;
    self->unk_290 = 0;
}

void func_80C0250C(EnBomjimb* self) {
    EnBomjimb_ChangeAnim(self, ENBOMJIMB_ANIM_TAUNT, 1.0f);
    self->actor.speed = 0.0f;
    self->unk_2D6 = BINANG_ROT180(self->actor.yawTowardsPlayer);
    self->unk_2D4 = 0;
    func_80C012E0(self);
    self->unk_2CA = 6;
    self->actionFunc = func_80C02570;
}
}
