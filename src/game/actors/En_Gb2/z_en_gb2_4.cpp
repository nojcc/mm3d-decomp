/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gb2/z_en_gb2.c.
 * FUN_002ef588 (0x2EF588) is mm's EnGb2_OverrideLimbDraw, by the draw that passes it (0x39922C, in the actor's
 * profile): it turns the limb's matrix about x where mm turns about y. The head is limb 6 (0x2EF58C), and mm's hidden
 * limb 1 is not here. */
#include "game/actors/En_Gb2/z_en_gb2.h"

extern "C" {

s32 FUN_002ef588(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnGb2* self = (EnGb2*)thisx;

    if (limbIndex == 6) {
        Mtx_RotateXS(mtx, self->headRot.y, MTXMODE_APPLY);
    }
    return false;
}
}
