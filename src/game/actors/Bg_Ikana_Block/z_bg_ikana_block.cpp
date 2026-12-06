/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikana_Block/z_bg_ikana_block.c. Function bodies unchanged but for `this`, which is `self`
 * in C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Ikana_Block/z_bg_ikana_block.h"

extern "C" {

void func_80B7F0A4(BgIkanaBlock* self) {
    self->unk_22B = 0;
    self->unk_22C &= ~7;
    self->unk_22C |= 1;
    self->actionFunc = func_80B7F0D0;
}
}
