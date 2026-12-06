/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Kzsaku/z_obj_kzsaku.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and func_80C08CB0's timer,
 * which counts to 30 in MM3D, not 20; func_80C08BBC is static here because MM3D inlines it. */
#include "game/actors/Obj_Kzsaku/z_obj_kzsaku.h"

extern "C" {

static void func_80C08BBC(ObjKzsaku* self) {
    self->actionFunc = ObjKzsaku_Rise;
}

void ObjKzsaku_Idle(ObjKzsaku* self, PlayState* play) {
    if (Flags_GetSwitch(play, self->switchFlag)) {
        func_80C08BBC(self);
    }
}

void func_80C08CB0(ObjKzsaku* self, PlayState* play) {
    if (self->timer <= 30) {
        if (self->timer == 30) {
            if (CutsceneManager_GetCurrentCsId() == self->dyna.actor.csId) {
                CutsceneManager_Stop(self->dyna.actor.csId);
            }
            self->timer = 31;
        } else {
            self->timer++;
        }
    }
}
}
