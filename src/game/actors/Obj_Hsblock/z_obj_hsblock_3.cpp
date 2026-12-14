/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Hsblock/z_obj_hsblock.c.
 * FUN_005292a0, mm's func_8093E0A0, in its own unit. The switch sets the action directly; mm calls func_8093E0E8, which
 * only does that store. Another game copy shares the code shape, so the name is FUN_. `this` is `self`. */
#include "game/actors/Obj_Hsblock/z_obj_hsblock.h"

extern "C" {

void FUN_005292a0(ObjHsblock* self, PlayState* play) {
    if (Flags_GetSwitch(play, OBJHSBLOCK_GET_SWITCH_FLAG(&self->dyna.actor))) {
        self->actionFunc = func_8093E10C;
    }
}
}
