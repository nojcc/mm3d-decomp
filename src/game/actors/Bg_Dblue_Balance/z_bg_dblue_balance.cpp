/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Dblue_Balance/z_bg_dblue_balance.c. Function bodies unchanged but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Dblue_Balance/z_bg_dblue_balance.h"

extern "C" {

void func_80B8335C(BgDblueBalance* self, PlayState* play) {
    if (!Flags_GetSwitch(play, BGDBLUEBALANCE_GET_SWITCH_FLAG(&self->dyna.actor))) {
        self->unk_228 = -0x14;
        func_80B833A8(self);
    }
}

void func_80B8330C(BgDblueBalance* self, PlayState* play) {
    self->isSwitchPressed = DynaPolyActor_IsSwitchPressed(&self->dyna);
    self->isHeavySwitchPressed = DynaPolyActor_IsHeavySwitchPressed(&self->dyna);
}
}
