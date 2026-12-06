/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Iknin_Susceil/z_bg_iknin_susceil.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Iknin_Susceil/z_bg_iknin_susceil.h"

extern "C" {

static void func_80C0ACD4(BgIkninSusceil* self) {
    self->actionFunc = func_80C0ACE8;
}

void func_80C0AC90(BgIkninSusceil* self, PlayState* play) {
    if (Flags_GetSwitch(play, SUSCEIL_GET_SWITCH_FLAG(&self->dyna.actor))) {
        func_80C0ACD4(self);
    }
}
}
