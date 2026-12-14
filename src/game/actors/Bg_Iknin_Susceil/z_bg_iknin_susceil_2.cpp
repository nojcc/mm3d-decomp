/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Iknin_Susceil/z_bg_iknin_susceil.c.
 * func_80C0ACE8, in its own unit so the static in z_bg_iknin_susceil.cpp stays inlined. `this` is `self`.
 * IsNext takes 0 and Queue takes 1. func_80C0AD44 is the action store and the velocity of 5. */
#include "game/actors/Bg_Iknin_Susceil/z_bg_iknin_susceil.h"

extern "C" {

static void func_80C0AD44(BgIkninSusceil* self) {
    self->actionFunc = func_80C0AD64;
    self->dyna.actor.velocity.y = 5.0f;
}

void func_80C0ACE8(BgIkninSusceil* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        func_80C0AD44(self);
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}
}
