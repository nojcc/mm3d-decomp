/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Swprize/z_obj_swprize.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the parameter, which is
 * declared as the ObjSwprize it is rather than cast from Actor. */
#include "game/actors/Obj_Swprize/z_obj_swprize.h"

extern "C" {

static void ObjSwprize_SetupDoNothing(ObjSwprize* self) {
    self->actionFunc = ObjSwprize_DoNothing;
}

static void func_80C25640(ObjSwprize* self) {
    self->actionFunc = func_80C25654;
}

void ObjSwprize_Init(ObjSwprize* self, PlayState* play) {
    if (Flags_GetSwitch(play, OBJ_SWPRIZE_GET_SWITCH_FLAG(&self->actor))) {
        ObjSwprize_SetupDoNothing(self);
    } else {
        func_80C25640(self);
    }
}
}
