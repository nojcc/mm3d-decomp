/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Haka_Curtain/z_bg_haka_curtain.c.
 * func_80B6DD00, in its own unit so the matched functions in z_bg_haka_curtain.cpp stay as they are.
 * `this` is `self`. IsNext takes 0 and Queue takes 1. The next action is the empty function at 0x30E9E0. */
#include "game/actors/Bg_Haka_Curtain/z_bg_haka_curtain.h"

extern "C" {

void FUN_00340c0c(BgHakaCurtain* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        self->actionFunc = func_80B6DD5C;
        return;
    }
    CutsceneManager_Queue(self->dyna.actor.csId, 1);
}
}
