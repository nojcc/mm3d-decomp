/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Fu_Mato/z_en_fu_mato.c. Function bodies unchanged but for `this`, which is `self` in C++
 * as in zeldaret/oot3d; func_80ACE508 is static here because MM3D inlines it. */
#include "game/actors/En_Fu_Mato/z_en_fu_mato.h"

extern "C" {

static void func_80ACE508(EnFuMato* self) {
    self->actionFunc = func_80ACE51C;
}

void func_80ACE4C8(EnFuMato* self, PlayState* play) {
    EnFu* fu = (EnFu*)self->dyna.actor.parent;

    if ((fu->unk_54A == 0) && (fu->unk_542 == 0)) {
        func_80ACE508(self);
    }
}

void func_80ACE4B4(EnFuMato* self) {
    self->actionFunc = func_80ACE4C8;
}
}
