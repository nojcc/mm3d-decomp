/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bomjimb/z_en_bomjimb.c.
 * func_80C01494, in its own unit so the matched functions in the other units stay as they are.
 * func_80C012E0 is inlined: it clears unk_2C0, unk_2AE, unk_2B0, unk_2CC and unk_290. */
#include "game/actors/En_Bomjimb/z_en_bomjimb.h"

extern "C" {

static void func_80C012E0(EnBomjimb* self) {
    self->unk_2C0 = 0;
    self->unk_2AE = 0;
    self->unk_2B0 = 0;
    self->unk_2CC = 0;
    self->unk_290 = 0;
}

void func_80C01494(EnBomjimb* self) {
    func_80C012E0(self);
    Math_Vec3f_Copy(&self->unk_2A0, &self->actor.world.pos);
    self->unk_2CA = 3;
    self->actionFunc = func_80C014E4;
}
}
