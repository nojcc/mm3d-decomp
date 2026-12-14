/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.c.
 * ObjTokeidai_Counterweight_Collapse, in its own unit so the static in z_obj_tokeidai.cpp stays inlined.
 * `this` is `self`. The spin step is 0x64 at 30 frames a second, which is 0x43. */
#include "game/actors/Obj_Tokeidai/z_obj_tokeidai.h"

extern "C" {

void ObjTokeidai_Counterweight_Collapse(ObjTokeidai* self, PlayState* play) {
    if (self->actor.world.pos.y < 0.0f) {
        self->actionFunc = ObjTokeidai_DoNothing;
    } else {
        self->xRotation += (s16)(s32)(0x64 * 2.0f / 3.0f + 0.5f);
        Actor_MoveWithGravity(&self->actor);
    }
}
}
