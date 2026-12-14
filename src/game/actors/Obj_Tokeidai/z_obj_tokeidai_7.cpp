/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.c.
 * ObjTokeidai_WallClock_Idle, in its own unit so the rotate helpers stay calls. `this` is `self`. */
#include "game/actors/Obj_Tokeidai/z_obj_tokeidai.h"

extern "C" {

void ObjTokeidai_WallClock_Idle(ObjTokeidai* self, PlayState* play) {
    self->clockTime = CURRENT_TIME;
    ObjTokeidai_RotateOnMinuteChange(self, true);
    ObjTokeidai_RotateOnHourChange(self, play);
}
}
