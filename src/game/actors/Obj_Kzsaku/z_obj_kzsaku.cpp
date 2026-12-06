/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Kzsaku/z_obj_kzsaku.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d; func_80C08BBC is static here
 * because MM3D inlines it. */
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
}
