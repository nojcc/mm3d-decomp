/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bsb/z_en_bsb.c.
 * EnBsb_OverrideLimbDrawOpa (0x29CEEC). `this` is `self`. MM3D's: the limb's matrix is rotated where mm adds to the
 * limb's rotation, the limbs are numbered differently (0x29CF14 to 0x29CF8C), and mm's display list changes and env
 * color are not there. */
#include "game/actors/En_Bsb/z_en_bsb.h"

extern "C" {

s32 EnBsb_OverrideLimbDrawOpa(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnBsb* self = (EnBsb*)thisx;

    if (self->unk_02B0 == 0) {
        if (limbIndex == 8) {
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_0310.x));
            Mtx_RotateYS(mtx, self->unk_0310.y, MTXMODE_APPLY);
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_0310.z));
        }

        if (limbIndex == 5) {
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_0316.x));
            Mtx_RotateYS(mtx, self->unk_0316.y, MTXMODE_APPLY);
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_0316.z));
        }
    } else if (limbIndex == self->unk_02B0) {
        if ((limbIndex == 0) || (limbIndex == 2) || (limbIndex == 3) || (limbIndex == 4) || (limbIndex == 5) ||
            (limbIndex == 6) || (limbIndex == 7) || (limbIndex == 8) || (limbIndex == 9) || (limbIndex == 11) ||
            (limbIndex == 12) || (limbIndex == 14) || (limbIndex == 15) || (limbIndex == 16) || (limbIndex == 17) ||
            (limbIndex == 18) || (limbIndex == 19)) {
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_031C.x));
            Mtx_RotateYS(mtx, self->unk_031C.y, MTXMODE_APPLY);
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_031C.z));
        }
    }

    return false;
}
}
