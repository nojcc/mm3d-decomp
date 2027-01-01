/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zo/z_en_zo.c. FUN_005361dc (0x5361DC) is mm's EnZo_OverrideLimbDraw, the override of
 * FUN_0036b380, the draw slot of the actor's profile (0x687734). `this` is `self`. MM3D's: it is given the limb's
 * matrix and turns that, also where mm adds the fidget's angles to rot; the angle about z is not cut to an s16 first
 * (0x5363B8 to 0x5363C8); and the limbs are in a switch, as they are compared in ascending order (0x5361E0 to
 * 0x536214) while the head's code comes first (0x536220). */
#include "game/actors/En_Zo/z_en_zo.h"

extern "C" {

s32 FUN_005361dc(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnZo* self = (EnZo*)thisx;

    switch (limbIndex) {
        case ZORA_LIMB_HEAD:
            Mtx_Translate(mtx, 1500.0f, 0.0f, 0.0f);
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->headRot.y));
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD((s16)-self->headRot.x));
            Mtx_Translate(mtx, -1500.0f, 0.0f, 0.0f);
            break;

        case ZORA_LIMB_TORSO:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD((s16)-self->upperBodyRot.y));
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD((s16)-self->upperBodyRot.x));
            // fallthrough
        case ZORA_LIMB_LEFT_UPPER_ARM:
        case ZORA_LIMB_RIGHT_UPPER_ARM:
            Mtx_RotateYSInline(mtx, TRUNCF_BINANG(Math_SinS(self->fidgetTableY[limbIndex]) * 200.0f), MTXMODE_APPLY);
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(Math_CosS(self->fidgetTableZ[limbIndex]) * 200.0f));
            break;
    }

    return false;
}
}
