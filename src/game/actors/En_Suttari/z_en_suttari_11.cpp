/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Suttari/z_en_suttari.c
 * EnSuttari_OverrideLimbDraw. `this` is `self`. MM3D's: it is given the limb's matrix and turns that, with no dList,
 * pos or rot; mm's limb 0x0F is 9 (0x535DE4), and the limbs that fidget are 8, 10 and 13, mm's 8, 9 and 0xC (0x535E08
 * to 0x535E14); the torso's angles are not negated (0x535EC0 to 0x535EF4); and the fidget's angles turn the matrix
 * about Y and Z, where mm adds them to rot (0x535EF8 to 0x535F68). */
#include "game/actors/En_Suttari/z_en_suttari.h"

extern "C" {

s32 EnSuttari_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnSuttari* self = (EnSuttari*)thisx;

    if (limbIndex == 9) {
        if (!(self->flags1 & 4)) {
            Mtx_Translate(mtx, 1500.0f, 0.0f, 0.0f);
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk3F2));
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD((s16)-self->headRot.x));
            Mtx_Translate(mtx, -1500.0f, 0.0f, 0.0f);
        }
    }
    if (limbIndex == 8) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->torsoRot.y));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->torsoRot.x));
    }
    if ((limbIndex == 8) || (limbIndex == 10) || (limbIndex == 13)) {
        Mtx_RotateYS(mtx, TRUNCF_BINANG(Math_SinS(self->fidgetTableY[limbIndex]) * 200.0f), MTXMODE_APPLY);
        FUN_0022ae28(mtx, MTXMODE_APPLY,
                     BINANG_TO_RAD(TRUNCF_BINANG(Math_CosS(self->fidgetTableZ[limbIndex]) * 200.0f)));
    }
    return false;
}
}
