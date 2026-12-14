/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c.
 * func_80938358, in its own unit so the matched functions in the other units stay as they are. `this` is `self`. */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

void func_80938358(ObjBean* self, PlayState* play) {
    self->unk_1E8(self);

    if (self->unk_1B2 <= 0) {
        CutsceneManager_Stop(self->dyna.actor.csId);
        func_80937FB0(self);
    }
}
}
