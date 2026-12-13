/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Dblue_Balance/z_bg_dblue_balance.c. BgDblueBalance_Update.
 * `this` is `self`. func_80B828E4 is inlined.
 * MM3D's: the rise is 2 toward 253, and the fall is 4 toward 4. */
#include "game/actors/Bg_Dblue_Balance/z_bg_dblue_balance.h"

extern "C" {

#ifdef NON_MATCHING
// play is moved into r0 after the switch mask, where the game moves it first
void BgDblueBalance_Update(Actor* thisx, PlayState* play) {
    BgDblueBalance* self = (BgDblueBalance*)thisx;

    self->unk_17A = self->unk_228;
    self->actionFunc(self, play);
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
#endif
}
