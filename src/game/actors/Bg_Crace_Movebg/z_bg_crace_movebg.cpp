/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Crace_Movebg/z_bg_crace_movebg.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Crace_Movebg/z_bg_crace_movebg.h"

extern "C" {

static void BgCraceMovebg_OpeningDoor_SetupOpen(BgCraceMovebg* self, PlayState* play) {
    self->targetDoorHeight = 180.0f;
    self->actionFunc = BgCraceMovebg_OpeningDoor_Open;
}

void BgCraceMovebg_OpeningDoor_Idle(BgCraceMovebg* self, PlayState* play) {
    if (Flags_GetSwitch(play, BG_CRACE_MOVEBG_GET_SWITCH_FLAG(&self->dyna.actor))) {
        BgCraceMovebg_OpeningDoor_SetupOpen(self, play);
    }
}
}
