/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ge3/z_en_ge3.c.
 * FUN_002ef854 (0x2EF854) is mm's EnGe3_OverrideLimbDraw, by the draw that passes it (0x3996F8, in the actor's
 * profile): MM3D gives it the limb's matrix, which it turns where mm changes rot. The head is limb 9 (0x2EF858). mm's
 * hidden limbs, colours and fidget are not here. */
#include "game/actors/En_Ge3/z_en_ge3.h"

extern "C" {

s32 FUN_002ef854(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnGe3* self = (EnGe3*)thisx;

    if (limbIndex == 9) {
        Mtx_RotateXS(mtx, self->headRot.y, MTXMODE_APPLY);
    }
    return false;
}
}
