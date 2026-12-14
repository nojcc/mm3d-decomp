/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Goron_Oyu/z_bg_goron_oyu.c.
 * func_80B40100, in its own unit so the matched functions in z_bg_goron_oyu.cpp stay as they are.
 * `this` is `self`. IsNext takes 0 and Queue takes 1. */
#include "game/actors/Bg_Goron_Oyu/z_bg_goron_oyu.h"

extern "C" {

void func_80B40100(BgGoronOyu* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->initCsId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->initCsId, &self->dyna.actor);
        self->actionFunc = func_80B40160;
    } else {
        CutsceneManager_Queue(self->initCsId, 1);
    }
}
}
