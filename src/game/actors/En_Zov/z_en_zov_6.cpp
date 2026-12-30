/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zov/z_en_zov.c.
 * EnZov_OverrideLimbDraw: MM3D's takes the limb's matrix, which it turns where mm changes rot (x by FUN_0021e974, z by
 * an inline Matrix_RotateZS). Limbs count from 0, so the head is 11 and the torso 10. The game compares with 10 before
 * 11 and has the head's code first (0x26B5E8), which is a switch, where mm has two ifs. */
#include "game/actors/En_Zov/z_en_zov.h"

extern "C" {

s32 EnZov_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnZov* self = (EnZov*)thisx;

    switch (limbIndex) {
        case 11:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->headRot.y));
            if ((self->unk_320 & 0x10) && (self->animIndex == LULU_ANIM_LOOK_DOWN)) {
                Mtx_RotateZS(mtx, self->headRot.x, MTXMODE_APPLY);
            }
            break;

        case 10:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->torsoRot.y));
            break;
    }
    return false;
}
}
