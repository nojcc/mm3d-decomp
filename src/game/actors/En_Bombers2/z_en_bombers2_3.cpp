/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombers2/z_en_bombers2.c:
 * EnBombers2_OverrideLimbDraw. */
#include "game/actors/En_Bombers2/z_en_bombers2.h"

extern "C" {

// FUN_00423660 (0x423660): mm's EnBombers2_OverrideLimbDraw. MM3D rotates the limb's matrix, which it is passed, where
// mm adds to the limb's angles: limb 7 (mm's 8) by unk_296 and limb 9 (mm's 0x11) by headRotX and headRotZ. The limbs
// mm hides here aren't in it (0x423678 to 0x423684).
s32 FUN_00423660(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnBombers2* self = (EnBombers2*)thisx;

    switch (limbIndex) {
        case 7:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_296));
            break;

        case 9:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->headRotX));
            Mtx_RotateZS(mtx, self->headRotZ, MTXMODE_APPLY);
            break;
    }
    return false;
}
}
