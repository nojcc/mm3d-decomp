/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Spdweb/z_bg_spdweb.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the second argument MM3D's
 * CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h); func_809CE1D0 is static here because
 * MM3D inlines it, and it sets unk_162 to 45 in MM3D (30 in mm). */
#include "game/actors/Bg_Spdweb/z_bg_spdweb.h"

extern "C" {

static void func_809CE1D0(BgSpdweb* self, PlayState* play) {
    self->unk_162 = 45;
    Flags_SetSwitch(play, self->switchFlag);

    if (self->dyna.actor.params == BGSPDWEB_FF_0) {
        self->actionFunc = func_809CE234;
    } else {
        self->actionFunc = func_809CE830;
    }
}

void func_809CEEAC(BgSpdweb* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        func_809CE1D0(self, play);
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}
}
