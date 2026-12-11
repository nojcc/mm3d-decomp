/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Kin2_Shelf/z_bg_kin2_shelf.c:
 * func_80B700A8, as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. It is in its own unit because
 * func_80B70230 and func_80B704B4 (z_bg_kin2_shelf.cpp) call it out of line, where armcc would inline it. */
#include "game/actors/Bg_Kin2_Shelf/z_bg_kin2_shelf.h"

extern "C" {

void func_80B700A8(BgKin2Shelf* self) {
    self->unk_165 = 0;
    self->actionFunc = func_80B700C0;
}
}
