/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Baba/z_en_baba.c.
 * EnBaba_OverrideLimbDraw (0x535308), passed as the override by EnBaba_Draw (0x3CAEC8). `this` is `self`. MM3D's: it is
 * given the limb's matrix and turns that, with no dList, pos or rot; the neck is limb 3 (0x53530C) and the limbs that
 * fidget are 1, 5 and 8 (0x535334 to 0x535340); headRot.x and torsoRot.y are not negated (0x53538C, 0x5353E4); the
 * fidget's angles turn the matrix about Y and Z, where mm adds them to rot (0x53542C to 0x535494); and the bag is not
 * hidden here. */
#include "game/actors/En_Baba/z_en_baba.h"

extern "C" {

s32 EnBaba_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnBaba* self = (EnBaba*)thisx;

    if (limbIndex == 3) {
        Mtx_Translate(mtx, 1500.0f, 0.0f, 0.0f);
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->headRot.y));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->headRot.x));
        Mtx_Translate(mtx, -1500.0f, 0.0f, 0.0f);
    }
    if (limbIndex == 1) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->torsoRot.y));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD((s16)-self->torsoRot.x));
    }
    if ((limbIndex == 3) && self->msgFading && ((play->frames % 2) == 0)) {
        Mtx_Translate(mtx, 40.0f, 0.0f, 0.0f);
    }
    if ((limbIndex == 1) || (limbIndex == 5) || (limbIndex == 8)) {
        Mtx_RotateYS(mtx, TRUNCF_BINANG(Math_SinS(self->fidgetTableY[limbIndex]) * 200.0f), MTXMODE_APPLY);
        FUN_0022ae28(mtx, MTXMODE_APPLY,
                     BINANG_TO_RAD(TRUNCF_BINANG(Math_CosS(self->fidgetTableZ[limbIndex]) * 200.0f)));
    }
    return false;
}
}
