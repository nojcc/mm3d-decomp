/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Demo/z_obj_demo.c.
 * ObjDemo_Update. `this` is `self`. The switch is the whole params halfword, and 0xFF leaves the actor alive. */
#include "game/actors/Obj_Demo/z_obj_demo.h"

extern "C" {

void ObjDemo_Update(Actor* thisx, PlayState* play) {
    ObjDemo* self = (ObjDemo*)thisx;

    if ((self->actor.params != 0xFF) && Flags_GetSwitch(play, self->actor.params)) {
        Actor_Kill(&self->actor);
        return;
    }
    self->actionFunc(self, play);
}
}
