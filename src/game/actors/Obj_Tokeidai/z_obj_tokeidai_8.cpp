/* armcc 5.04 b82 matched TU. */
/* ObjTokeidai_TerminaFieldWalls_Collapse (0x38164C). From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.c.
 * As mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D's steps the walls by 27 where mm steps
 * them by 0x28. */
#include "game/actors/Obj_Tokeidai/z_obj_tokeidai.h"

extern "C" {

void ObjTokeidai_TerminaFieldWalls_Collapse(ObjTokeidai* self, PlayState* play) {
    if (self->actor.shape.rot.x < 0x4000) {
        self->actor.shape.rot.x += 27;
    }
}
}
