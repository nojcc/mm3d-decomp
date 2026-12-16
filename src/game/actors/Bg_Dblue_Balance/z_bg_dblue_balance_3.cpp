/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Balance/z_bg_dblue_balance.c.
 * func_80B833A8, which z_bg_dblue_balance.cpp calls out of line, as mm's (the US version's two fields). `this` is
 * `self`. */
#include "game/actors/Bg_Dblue_Balance/z_bg_dblue_balance.h"

extern "C" {

void func_80B833A8(BgDblueBalance* self) {
    self->unk_186 = 0;
    self->unk_187 = 0;
    self->actionFunc = func_80B833C4;
}
}
