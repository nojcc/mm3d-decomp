/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Blockstop/z_obj_blockstop.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the parameter, which is
 * declared as the ObjBlockstop it is rather than cast from Actor. */
#include "game/actors/Obj_Blockstop/z_obj_blockstop.h"

extern "C" {

void ObjBlockstop_Init(ObjBlockstop* self, PlayState* play) {
    if (Flags_GetSwitch(play, OBJBLOCKSTOP_GET_SWITCH_FLAG(&self->actor))) {
        Actor_Kill(&self->actor);
    }
    self->actionFunc = ObjBlockstop_CheckForBlock;
}
}
