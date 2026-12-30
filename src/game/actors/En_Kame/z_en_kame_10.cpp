/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kame/z_en_kame.c.
 * EnKame_OverrideLimbDraw, by its place in EnKame_Draw (0x3D0D3C). `this` is `self`. MM3D's: it scales the limb's
 * matrix, which it is given, where mm scales the current one (0x2C13CC, 0x2C1440), and the limbs have other numbers
 * (0x2C13A0 to 0x2C13BC; object_tl.h). */
#include "game/actors/En_Kame/z_en_kame.h"
#include "object_tl.h"

extern "C" {

s32 FUN_002c1388(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnKame* self = (EnKame*)thisx;

    if ((self->actionFunc == EnKame_RetreatIntoShell) || (self->actionFunc == EnKame_EmergeFromShell)) {
        if (limbIndex == SNAPPER_LIMB_HEAD) {
            Mtx_Scale(mtx, self->limbScaleXZ, self->limbScaleY, self->limbScaleXZ);
        } else if ((limbIndex == SNAPPER_LIMB_BACK_RIGHT_LEG) || (limbIndex == SNAPPER_LIMB_BACK_LEFT_LEG) ||
                   (limbIndex == SNAPPER_LIMB_FRONT_RIGHT_LEG) || (limbIndex == SNAPPER_LIMB_FRONT_LEFT_LEG)) {
            Mtx_Scale(mtx, self->limbScaleXZ, self->limbScaleY, self->limbScaleY);
        }
    }

    return false;
}
}
