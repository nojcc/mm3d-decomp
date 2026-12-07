/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Nozoki/z_obj_nozoki.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D reads mm's file-level D_80BA36B8 from PlayState, and its timer of
 * 105 is mm's 70 scaled for 30 frames a second. */
#include "game/actors/Obj_Nozoki/z_obj_nozoki.h"

extern "C" {

void func_80BA311C(ObjNozoki* self, PlayState* play) {
    if (self->unk_15D == 0) {
        if (Flags_GetSwitch(play, OBJNOZOKI_GET_SWITCH_FLAG1(&self->dyna.actor))) {
            self->unk_15D = 1;
            self->unk_15E = 105;
        }
    } else if (self->unk_15D == 1) {
        if (play->unk_CE2C > 40.0f) {
            self->unk_15D = 2;
            Actor_PlaySfx(&self->dyna.actor, NA_SE_PL_SIT_ON_HORSE);
        } else if (self->unk_15E != 0) {
            if (DECR(self->unk_15E) == 0) {
                Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_CONVEYOR_SHUTTER_OPEN);
            }
        } else {
            Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y + 50.0f, 4.0f);
        }
    } else {
        Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y, 4.0f);
    }
}
}
