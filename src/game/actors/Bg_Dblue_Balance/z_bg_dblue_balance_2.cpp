/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Dblue_Balance/z_bg_dblue_balance.c. BgDblueBalance_Update.
 * `this` is `self`. func_80B828E4 is static: MM3D inlines it.
 * MM3D's: the alpha rises by 2 below 253 (0x503B58; mm: by 3 below 252) and falls by 4 above 4 (0x503B70; mm: by 6
 * from 7). */
#include "game/actors/Bg_Dblue_Balance/z_bg_dblue_balance.h"

extern "C" {

static void func_80B828E4(BgDblueBalance* self, PlayState* play) {
    if (Flags_GetSwitch(play, BGDBLUEBALANCE_GET_SWITCH_FLAG(&self->dyna.actor)) && (self->unk_17D <= 0)) {
        if (self->unk_183 >= 253) {
            self->unk_183 = 255;
        } else {
            self->unk_183 += 2;
        }
    } else if (self->unk_183 <= 4) {
        self->unk_183 = 0;
    } else {
        self->unk_183 -= 4;
    }
}

void BgDblueBalance_Update(Actor* thisx, PlayState* play) {
    BgDblueBalance* self = (BgDblueBalance*)thisx;

    self->unk_17A = self->unk_228;

    self->actionFunc(self, play);

    func_80B828E4(self, play);
}
}
