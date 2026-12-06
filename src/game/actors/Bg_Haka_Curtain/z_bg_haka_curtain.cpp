/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Haka_Curtain/z_bg_haka_curtain.c. Function bodies unchanged but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d; func_80B6DCEC is static here because MM3D inlines it. */
#include "game/actors/Bg_Haka_Curtain/z_bg_haka_curtain.h"

extern "C" {

static void func_80B6DCEC(BgHakaCurtain* self) {
    self->actionFunc = func_80B6DD00;
}

void func_80B6DCAC(BgHakaCurtain* self, PlayState* play) {
    if (Flags_GetClear(play, self->dyna.actor.room)) {
        func_80B6DCEC(self);
    }
}
}
