/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fish/z_en_fish.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_8091D660 is
 * static (MM3D inlines it) and changes animation 21 by index, and the swim timer comes from FUN_001f7488, MM3D's
 * frame-scaled Rand_S16Offset. */
#include "game/actors/En_Fish/z_en_fish.h"

extern "C" {

static void func_8091D660(EnFish* self) {
    FUN_0046bf8c(&self->skelAnime, ENFISH_ANIM_SWIM, 1.0f, 0.0f, FUN_00240c0c(&self->skelAnime, ENFISH_ANIM_SWIM),
                 ANIMMODE_LOOP_INTERP, 2.0f);
}

void func_8091E070(EnFish* self) {
    static s16 D_8091FAD4[] = { 20, 30, 40 };
    s16 phi_a1;

    self->actor.gravity = 0.0f;
    self->actor.terminalVelocity = 0.0f;

    if ((Rand_Next() % 4) == 0) {
        if (((Rand_Next() % 8) == 0) && (self->unk_278 != 0)) {
            phi_a1 = 80;
        } else {
            phi_a1 = 45;
        }
    } else {
        phi_a1 = D_8091FAD4[self->unk_278];
    }
    self->unk_240 = FUN_001f7488(15, phi_a1);
    self->updBgCheckInfoFlags = 0;
    self->unk_26E = 400;
    self->unk_272 = 400;
    self->unk_26C = 0;
    func_8091D660(self);
    self->unkFunc = func_8091E128;
}

void func_8091E2E0(EnFish* self) {
    self->actor.gravity = 0.0f;
    self->actor.terminalVelocity = 0.0f;
    self->unk_240 = FUN_001f7488(10, 40);
    self->updBgCheckInfoFlags = 0;
    self->unk_26E = 400;
    self->unk_272 = 400;
    self->unk_268 = 0;
    self->unk_26C = 0;
    func_8091D660(self);
    self->unkFunc = func_8091E34C;
}
}
