/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Crace_Movebg/z_bg_crace_movebg.c.
 * BgCraceMovebg_OpeningDoor_Open, in its own unit so the matched functions in z_bg_crace_movebg.cpp are left
 * alone. `this` is `self`. The do-nothing setup is inlined as the action store. */
#include "game/actors/Bg_Crace_Movebg/z_bg_crace_movebg.h"

extern "C" {

void BgCraceMovebg_OpeningDoor_Open(BgCraceMovebg* self, PlayState* play) {
    Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_STONEDOOR_OPEN_S);
    Math_SmoothStepToF(&self->doorHeight, self->targetDoorHeight, 2.0f, self->openSpeed, 0.01f);
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + self->doorHeight;
    if (self->doorHeight == self->targetDoorHeight) {
        self->actionFunc = BgCraceMovebg_OpeningDoor_DoNothing;
    }
}
}
