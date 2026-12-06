/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma_Yto/z_en_ma_yto.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the FALLTHROUGH
 * attribute macro, which is a comment here. */
#include "game/actors/En_Ma_Yto/z_en_ma_yto.h"

extern "C" {

void EnMaYto_KeepLookingForRomani(EnMaYto* self, PlayState* play) {
    if (EnMaYto_TryFindRomani(self, play) == 2) {
        EnMaYto_ChooseAction(self, play);
    }
}

s32 EnMaYto_HasSpokenToPlayer(void) {
    switch (CURRENT_DAY) {
        case 3:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_10)) {
                return true;
            }
            // fallthrough
        case 2:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_08)) {
                return true;
            }
            // fallthrough
        case 1:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_04)) {
                return true;
            }
            break;

        default:
            break;
    }
    return false;
}
}
