/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Crow/z_en_crow.c.
 * FUN_00375060 (0x375060), mm's EnCrow_OverrideLimbDraw. `this` is `self`. MM3D's: the limbs count from 0, so each is
 * one below mm's, and the turn is applied to the limb's matrix by Mtx_RotateYS where mm adds it to rot->y. The frame is
 * read by calling FUN_004d19ec (0x375098, 0x3750E4), and the actor comes as an EnCrow*. */
#include "game/actors/En_Crow/z_en_crow.h"

extern "C" {

s32 FUN_00375060(PlayState* play, s32 limbIndex, MtxF* mtx, EnCrow* self) {
    if (self->actor.colChkInfo.health != 0) {
        if (limbIndex == OBJECT_CROW_LIMB_UPPER_TAIL - 1) {
            Mtx_RotateYS(mtx, TRUNCF_BINANG(0xC00 * Math_SinF(FUN_004d19ec(&self->skelAnime) * (M_PIf / 4))),
                         MTXMODE_APPLY);
        } else if (limbIndex == OBJECT_CROW_LIMB_TAIL - 1) {
            Mtx_RotateYS(mtx, TRUNCF_BINANG(0x1400 * Math_SinF((FUN_004d19ec(&self->skelAnime) + 2.5f) * (M_PIf / 4))),
                         MTXMODE_APPLY);
        }
    }
    return false;
}
}
