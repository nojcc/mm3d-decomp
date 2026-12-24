/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Daiku2/z_en_daiku2.c. func_80BE6CFC, in its own unit. `this` is `self`. The stores are
 * in Grezzo's order, not mm's. */
#include "game/actors/En_Daiku2/z_en_daiku2.h"

extern "C" {

void func_80BE6CFC(EnDaiku2* self) {
    EnDaiku2_ChangeAnim(self, ENDAIKU2_ANIM_3);
    self->unk_264 = 0.0f;
    self->unk_288 = 2;
    self->actionFunc = func_80BE6D40;
}
}
