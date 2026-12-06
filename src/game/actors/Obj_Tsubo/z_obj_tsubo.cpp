/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Tsubo/z_obj_tsubo.c. Function bodies unchanged but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d. */
#include "game/actors/Obj_Tsubo/z_obj_tsubo.h"

extern "C" {

void func_809289B4(ObjTsubo* self) {
    self->actor.draw = ObjTsubo_Draw;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->unk_258 = false;
    self->actionFunc = func_809289E4;
}
}
