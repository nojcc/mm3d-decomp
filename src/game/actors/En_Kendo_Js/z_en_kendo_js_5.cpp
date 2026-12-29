/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kendo_Js/z_en_kendo_js.c.
 * FUN_002f0084 (0x2F0084) is mm's EnKendoJs_OverrideLimbDraw, by the draw that passes it (0x47F5C0, in the actor's
 * profile): it turns the limb's matrix about x by headRot.y, where mm subtracts headRot.y from rot->y. The head is limb
 * 8 (0x2F0088). */
#include "game/actors/En_Kendo_Js/z_en_kendo_js.h"

extern "C" {

s32 FUN_002f0084(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnKendoJs* self = (EnKendoJs*)thisx;

    if (limbIndex == 8) {
        Mtx_RotateXS(mtx, self->headRot.y, MTXMODE_APPLY);
    }
    return false;
}
}
