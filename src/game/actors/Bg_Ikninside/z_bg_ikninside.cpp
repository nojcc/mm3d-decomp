/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikninside/z_bg_ikninside.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the second argument MM3D's
 * CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h). */
#include "game/actors/Bg_Ikninside/z_bg_ikninside.h"

extern "C" {

void func_80C07230(BgIkninside* self, PlayState* play) {
    if (self->dyna.actor.csId == CS_ID_NONE) {
        self->actionFunc = func_80C07220;
    } else if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    } else if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        self->actionFunc = func_80C07220;
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}
}
