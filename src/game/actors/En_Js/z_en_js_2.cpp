/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Js/z_en_js.c: EnJs_Destroy, which
 * calls func_809692A8 (z_en_js.cpp) out of line, where armcc would inline it in one unit. Body as mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - EnJs_Destroy switches on ENJS_GET_TYPE and passes ENJS_GET_TYPE to func_809692A8 where mm keeps it in paramsF,
 *   and after the switch it frees the skeleton with FUN_001fd148 (MM3D only). Its Collider_DestroyCylinder call is
 *   the game's `mov r0, #1` (armlink's --inline).
 * - func_80969400 is static: MM3D inlines it into EnJs_Destroy. It indexes its masksGivenOnMoon pointer where mm
 *   indexes gSaveContext.masksGivenOnMoon again, and clears the child's three bytes in one chained assignment (the
 *   game stores them last to first). */
#include "game/actors/En_Js/z_en_js.h"

extern "C" {

static void func_80969400(s32 arg0) {
    u8* masksGivenOnMoon = gCommonData.masksGivenOnMoon;
    u8* temp_v0 = &masksGivenOnMoon[arg0 * 3];

    if ((arg0 >= 0) && (arg0 < 9)) {
        masksGivenOnMoon[0] &= ~temp_v0[0];
        masksGivenOnMoon[1] &= ~temp_v0[1];

        temp_v0[2] &= 0xF;
        masksGivenOnMoon[2] &= ~temp_v0[2];

        temp_v0[0] = temp_v0[1] = temp_v0[2] = 0;
    }
}

void EnJs_Destroy(Actor* thisx, PlayState* play) {
    EnJs* self = (EnJs*)thisx;

    Collider_DestroyCylinder(play, &self->collider);

    switch (ENJS_GET_TYPE(&self->actor)) {
        case 0:
            Play_DisableMotionBlur();
            break;

        case 5:
        case 6:
        case 7:
        case 8:
            if (!func_809692A8(ENJS_GET_TYPE(&self->actor))) {
                func_80969400(ENJS_GET_TYPE(&self->actor));
            }
            break;

        default:
            break;
    }
    FUN_001fd148(&self->skeleton.skelAnime);
}
}
